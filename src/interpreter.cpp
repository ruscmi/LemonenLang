/*
	lmnlang - GPL v2.0 - see LICENSE or main.cpp file for details
*/
#include "../include/interpreter.hpp"
#include "../include/lexer.hpp"
#include "../include/parser.hpp"
#include "../include/libs.hpp"
#include <fstream>
#include <format>
#include <iostream>
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif
#if defined(__linux__) || defined(__APPLE__)
#include <readline/readline.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#endif
#include <cmath>
#include <filesystem>
#include <thread>
#include <cstdlib>
#include <cstdio>
#include <chrono>
using namespace std;
static int calldepth = 0;
const int maxdepth = 250;
static int arraydepth = 0;
const int maxarrdepth = 250;
size_t utf8_len(string str) {
	size_t count = 0;
	for(unsigned char c : str) {
		if((c & 0xC0) != 0x80) count++;
	}
	return count;
}
string interpreter::execute_error(const string& msg,Node* node) {
	if(mode == false) {
	    cerr<<"\033[1;31m[Interpreter error]: "<<msg<<"\033[0m"<<endl;
	    if(node && !node->VAL.empty()) {
	        cerr<<" "<<node->line<<" |\n   |"<<"'"<<node->VAL<<"'"<<endl;
	        cerr<<"\033[1;34m     ^--------"<<"this in col:\033[0m"<<"["<<node->col<<"]"<<endl;
	    }else {
	        cerr<<node->line<<"|\n  | "<<"'"<<"  "<<"'"<<endl;
	        cerr<<"\033[1;34m   ^---unexpected end of input in col:\033[0m"<<"["<<node->col<<"]"<<endl;
	    }
	}else {
		code_error += "\033[1;31m[Interpreter error]: " + msg + "\033[0m" + "\n";
		if(node && !node->VAL.empty()) {
			code_error += (string)" " + to_string(node->line) + (string)" |\n   | '" + node->VAL + (string)"'" + "\n";
			code_error += (string)"\033[1;34m     ^--------" + (string)"this in col:\033[0m" + (string)"[" + to_string(node->col) + (string)"]" + "\n";			
		}else {
			code_error += to_string(node->line) + (string)"|\n  | " + (string)"\n";
			code_error += (string)"\033[1;34m   ^---unexpected end of input in col:\033[0m" + (string)"[" + to_string(node->col) + (string)"]" + "\n";
		}
		return code_error;
	}
	return "";
}
Value interpreter::evaluate(Node* node) {
	stackover_killer killer;
	if(CALLS >= MAXCALLS) {
		execute_error("stack overflow,bro",node);
		return ErrorValue{};
	}
	if(!node) { return AcceptValue{}; }
	if(node->KEY == ST_NUMBER) {
		try {
			double val = stod(node->VAL);
			double powed = pow(10,309);
			if(val < powed) {
				return val;
			}
			else {
				execute_error("number out of range",node);
				return ErrorValue{};
			}
		}
		catch(const std::out_of_range&) {
			execute_error("number out of range",node);
			return ErrorValue{};
		}
		catch(const std::invalid_argument&) {
			execute_error("invalid number format",node);
			return ErrorValue{};
		}
	}
	else if(node->KEY == ST_ARRAY_POP) {
		Value left = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(left)) return left;
		if(!holds_alternative<shared_ptr<ArrayValue>>(left)) {
			execute_error("need a array value on lmpop()",node);
			return ErrorValue{};
		} 
		auto getarr = get<shared_ptr<ArrayValue>>(left);
		getarr->pop();
		return AcceptValue{};
	}
	else if(node->KEY == ST_ADDASS) {
		Value left_expr = evaluate(node->left_index.get());
		Value right_expr = evaluate(node->right_index.get());
		bool founder_var = false;
		if(holds_alternative<ErrorValue>(left_expr) || holds_alternative<ErrorValue>(right_expr)) {
			execute_error("right or left expression have bad value",node);
			return ErrorValue{};
		}
		string getname_var = node->left_index->VAL;
		string getop = node->VAL;
		Value newval;
		if(getop == "+=") {
			if(holds_alternative<double>(left_expr) && holds_alternative<double>(right_expr)) {
				newval = get<double>(left_expr) + get<double>(right_expr);
			}
			else if(holds_alternative<string>(left_expr) && holds_alternative<string>(right_expr)) {
				newval = get<string>(left_expr) + get<string>(right_expr);
			}
			else if(holds_alternative<shared_ptr<ArrayValue>>(left_expr) && holds_alternative<shared_ptr<ArrayValue>>(right_expr)) {
				auto res = make_shared<ArrayValue>();
				auto left = get<shared_ptr<ArrayValue>>(left_expr);
				auto right = get<shared_ptr<ArrayValue>>(right_expr);
				res->elements.reserve(left->elements.size() + right->elements.size());
				res->elements.insert(res->elements.end(),left->elements.begin(),left->elements.end());
				res->elements.insert(res->elements.end(),right->elements.begin(),right->elements.end());
				newval = res;
			}else {
				execute_error("unknown data-type for += operator",node);
				return ErrorValue{};
			}
		}
		else if(getop == "-=" && holds_alternative<double>(left_expr) && holds_alternative<double>(right_expr)) {
			newval = get<double>(left_expr) - get<double>(right_expr);
		}
		else if(getop == "*=") {
			if(holds_alternative<double>(left_expr)) {
				if(holds_alternative<double>(right_expr)) {
					newval = get<double>(left_expr) * get<double>(right_expr);
				}
				else if(holds_alternative<string>(right_expr)) {
					if(get<double>(left_expr) > 1000000) {
						execute_error("expected limit of multiplication string",node);
						return ErrorValue{};
					} 
					string res = "";
					unsigned int i = 0;
					while(i < get<double>(left_expr)) {
						res += get<string>(left_expr);
						i++; 
					}
				}else {
					execute_error("unknown data-type for double add assignment operation",node);
					return ErrorValue{};
				}
			}
			else if(holds_alternative<string>(left_expr) && holds_alternative<double>(right_expr)) {
				if(get<double>(right_expr) > 1000000) {
					execute_error("expected limit of multiplication string",node);
					return ErrorValue{};
				} 
				string res = "";
				unsigned int i = 0;
				while(i < get<double>(right_expr)) {
					res += get<string>(left_expr);
					i++; 
				}
			}else {
				execute_error("unknown data-type for *= operator",node);
				return ErrorValue{};
			}
		}
		else if(getop == "/=" && holds_alternative<double>(left_expr) && holds_alternative<double>(right_expr)) {
			if(get<double>(right_expr) != 0) {
				newval = get<double>(left_expr) / get<double>(right_expr);
			}else {
				execute_error("cannot be divided by zero",node);
				return ErrorValue{};
			}
		}
		else if(getop == "%=" && holds_alternative<double>(left_expr) && holds_alternative<double>(right_expr)) {
			if(get<double>(right_expr) != 0) {
				newval = fmod(get<double>(left_expr),get<double>(right_expr));
			}
		}else {
			execute_error("unknown assignment operator",node);
			return ErrorValue{};
		}
		if(node->left_index->KEY == ST_INDEX) {
			index_complete(node->left_index.get(), newval , node);
		}
		else if(node->left_index->KEY == ST_VARIABLE) {
			for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
				auto find = it->find(getname_var);
				if(find != it->end()) {
					find->second = newval;
					founder_var = true;
					break;
				}
			}
			if(!founder_var)vars.back()[getname_var] = newval;
		}
		return AcceptValue{};
	}
	else if(node->KEY == ST_FASTGO) {
		Value iters = evaluate(node->right_index.get());
		if(holds_alternative<ErrorValue>(iters)) return iters;
		if(!holds_alternative<double>(iters)) {
			execute_error("need a number value of iterations",node);
			return ErrorValue{};
		}
		for(unsigned int i = 0; i < get<double>(iters); ++i) {
			if(node->block_while) {
				Value res_fn = evaluate(node->block_while.get());
				if(holds_alternative<ErrorValue>(res_fn) ||
				holds_alternative<Continuer>(res_fn) ||
				holds_alternative<Breaker>(res_fn)) {
					if(holds_alternative<Continuer>(res_fn)) continue;
					else if(holds_alternative<Breaker>(res_fn)) break;
					else return res_fn;
				}
			}
		}
		return AcceptValue{};
	}
	else if(node->KEY == ST_NULL) {
		return NullValue{};
	}
	else if(node->KEY == ST_PREF_INCREMENT) {
		bool found = false;
		string var_name = node->right_index->VAL;
		string valop = node->VAL;
		Value val = evaluate(node->right_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(!holds_alternative<double>(val)) {
			execute_error("need a num value on increment using (num++/--)",node);
			return ErrorValue{};
		}
		double getval = get<double>(val);
		double newval; 
		if(valop == "++") {
			newval = getval + 1;
		}
		else if(valop == "--") {
			newval = getval - 1;
		}
		else {
			execute_error("unknown increment operator: " + valop,node);
			return ErrorValue{};
		}
		if(node->right_index->KEY == ST_INDEX) {
			Value res = index_complete(node->right_index.get(), newval , node);
			if(holds_alternative<ErrorValue>(res)) return res;
		}
		if(node->right_index->KEY == ST_VARIABLE) {
			for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
				auto find = it->find(var_name);
				if(find != it->end()) {
					find->second = newval;
					found = true;
					break;
				}
			}
			if(!found) vars.back()[var_name] = newval;
		}
		return newval;
	}
	else if(node->KEY == ST_INCREMENT) {
		bool found = false;
		string var_name = node->left_index->VAL;
		string valop = node->VAL;
		Value val = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(!holds_alternative<double>(val)) {
			execute_error("need a num value on increment using (num++)",node);
			return ErrorValue{};
		}
		double getval = get<double>(val);
		double newval; 
		if(valop == "++") {
			newval = getval + 1;
		}
		else if(valop == "--") {
			newval = getval - 1;
		}
		else {
			execute_error("unknown increment operator: " + valop,node);
			return ErrorValue{};
		}
		if(node->left_index->KEY == ST_INDEX) {
			Value res = index_complete(node->left_index.get(), newval , node);
			if(holds_alternative<ErrorValue>(res)) return res;
		}
		if(node->left_index->KEY == ST_VARIABLE) {
			for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
				auto find = it->find(var_name);
				if(find != it->end()) {
					find->second = newval;
					found = true;
					break;
				}
			}
			if(!found) vars.back()[var_name] = newval;
		}
		return getval;
	}
	else if(node->KEY == ST_NOP) {
		return AcceptValue{};
	}
	else if(node->KEY == ST_OPERATOR && node->VAL == "u-") {
		Value val = evaluate(node->right_index.get());
		if(holds_alternative<ErrorValue>(val)) { return val; }
        if(holds_alternative<double>(val)) {
            return -get<double>(val);
        }else {
            execute_error("unary minus requires a number",node);
            return ErrorValue{"E: unary minus requires a number"};
        }
	}
	else if(node->KEY == ST_LMNLANG) {
		Value val = evaluate(node->right_index.get());
		Value lmnmode = node->lemonen_mode;
		if(holds_alternative<ErrorValue>(lmnmode)) return lmnmode; 
		if(holds_alternative<ErrorValue>(val)) return val;
		if(!holds_alternative<string>(val)) {
			execute_error("need a stringer value: lemonen(\"cmd to expression\")",node);
			return ErrorValue{};
		}
		interpreter inter;
		string code = get<string>(val);
		Parser parser; 
		LEX lexer;
		vector<Token> tokenize = lexer.tokenize(code);
		parser.setTokens(tokenize);
		string getmode = get<string>(lmnmode);
		if(getmode == "safe") {
			parser.mode = true;
			inter.mode = true;
			unique_ptr<Node>tree = parser.parse_program();
			if(parser.code_error != "") {
				inter.mode = false;
				return string(parser.code_error);
			}
			if(tree != nullptr) {
				Value res = inter.evaluate(tree.get());
				if(code_error != "") {
					string code_err = code_error;
					inter.mode = false;
					code_error = "";
					return string(code_err);
				}
				if(!holds_alternative<AcceptValue>(res)) {
					return res;
				}
			}else {
				return AcceptValue{};
			}
			inter.mode = false;
		}else {
			unique_ptr<Node>tree = parser.parse_program();
			if(tree != nullptr) {
				Value res = inter.evaluate(tree.get());
				if(!holds_alternative<AcceptValue>(res)) {
					return res;
				}
			}else {
				return AcceptValue{};
			}
		}
		return AcceptValue{};
	}
	else if(node->KEY == ST_TOSTR) {
		Value val = evaluate(node->right_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(holds_alternative<NullValue>(val)) return val;
		return to_string_val(val);
	}
	else if(node->KEY == ST_ISSTR) {
		Value val = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(!holds_alternative<string>(val)) {
			return false ? 1.0 : 0.0;
		}
		string str = get<string>(val);
		if(str.empty()) return false ? 1.0 : 0.0;
		for(unsigned char ch : str) {
			if(!isalpha(ch)) return false ? 1.0 : 0.0;
		}
		return false ? 1.0 : 0.0;
	}
	else if(node->KEY == ST_ISSPACE) {
		Value val = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(!holds_alternative<string>(val)) return false ? 1.0 : 0.0 ;
		string getspace = get<string>(val);
		if(getspace.empty()) return false ? 1.0 : 0.0 ;
		for(unsigned char ch : getspace) {
			if(!isspace(ch)) return false ? 1.0 : 0.0 ;
		}
		return false ? 1.0 : 0.0 ;
	}
	else if(node->KEY == ST_ISNUM) {
		Value val = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(val)) return val;
		if(holds_alternative<string>(val)) {
			string str = get<string>(val);
			if(str.empty()) return false ? 1.0 : 0.0;
			for(unsigned char ch : str) {
				if(!isdigit(ch)) return false ? 1.0 : 0.0;
			}
			return true ? 1.0 : 0.0;
		}
		if(holds_alternative<double>(val)) return true ? 1.0 : 0.0;
		return false ? 1.0 : 0.0;
 	}
 	else if(node->KEY == ST_RETURN) {
	    Value val = evaluate(node->right_index.get());
	    if(holds_alternative<ErrorValue>(val)) { return val; }
	    return make_shared<ReturnFunc>(ReturnFunc{move(val)});
	}
	else if(node->KEY == ST_EMPTY) {
		Value left = evaluate(node->left_index.get());
		if(holds_alternative<ErrorValue>(left)) {
			return left;
		}
		if(holds_alternative<NullValue>(left)) {
			execute_error("null value dont have lmpty method",node);
			return ErrorValue{};
		}
		if(holds_alternative<bool>(left)) {
			execute_error("boolean value dont have lmpty method",node);
			return ErrorValue{};
		}
		if(holds_alternative<string>(left)) {
			execute_error("string value dont have lmpty method",node);
			return ErrorValue{};
		}
		if(holds_alternative<double>(left)) {
			execute_error("double value dont have lmpty method",node);
			return ErrorValue{};
		}
		if(holds_alternative<shared_ptr<ArrayValue>>(left)) {
			auto arr = get<shared_ptr<ArrayValue>>(left);
			if(!arr) {
				execute_error("dont find array lmpty returned ErrorValue",node);
				return ErrorValue{};
			}
			return Value(arr->elements.empty());
		}
		if(holds_alternative<shared_ptr<DictValue>>(left)) {
			auto dict = get<shared_ptr<DictValue>>(left);
			if(!dict) {
				execute_error("dont find dictionary lmpty returned ErrorValue",node);
				return ErrorValue{};
			}
			return Value(dict->dict_val.empty());
		}
		return AcceptValue{};
	}
	else if(node->KEY == ST_FOR) {
	    if(node->children.size() < 4) {
            execute_error("for_node arguments return null value",node);
	        return ErrorValue{};
	    }
	    Value init_res = evaluate(node->children[0].get());
	    if(holds_alternative<ErrorValue>(init_res)) { return init_res; }
	    while(true) {
    	    bool is_true = false;
    	    Value cond_val = evaluate(node->children[1].get());
    	    if(holds_alternative<ErrorValue>(cond_val)) { return cond_val; }
    	    if(holds_alternative<double>(cond_val)) {
    	        double num = get<double>(cond_val);
    	        is_true = (num != 0.0);
    	    }
    	    else if(holds_alternative<bool>(cond_val)) {
    	        bool boolea = get<bool>(cond_val);
    	        is_true = boolea;
    	    }
    	    else {
    	        execute_error("unknown argument in for->arguments[1]",node);
    	        return ErrorValue{};
    	    }
    	    if(!is_true) {
    	        break;
    	    }
    	    Value body_res = evaluate(node->children[3].get());
    	    if(holds_alternative<Breaker>(body_res)) break;
    	    if(holds_alternative<ErrorValue>(body_res)) { return body_res; }
    	    Value step = evaluate(node->children[2].get());
    	    if(holds_alternative<ErrorValue>(step)) { return step; }
    	    if(holds_alternative<NullValue>(step)) return false;
			if(holds_alternative<Continuer>(body_res)) continue;
	    }
	    return AcceptValue{};
	}
	else if(node->KEY == ST_BLOCK) {
	    for(const auto& child : node->children) {
	        Value val = evaluate(child.get());
	        if(holds_alternative<ErrorValue>(val)) { return val; }
	        if(holds_alternative<Breaker>(val)) { return val; }
	        if(holds_alternative<Continuer>(val)) { return val; }
	        if(holds_alternative<shared_ptr<ReturnFunc>>(val)) { return val; }
	        if(holds_alternative<NullValue>(val)) { return val; }
	    }
	    return AcceptValue{};
	}
	else if(node->KEY == ST_FUNC) {
		vector<string>childs;
		vector<shared_ptr<Node>>def;
	    for(const auto& child : node->children) {
	        if(child->KEY == ST_VARIABLE) {
	            childs.push_back(child->VAL);
	            if(child->right_index != nullptr) {
	            	def.push_back(shared_ptr<Node>(move(child->right_index)));
	            }else {
	            	def.push_back(nullptr);
	            }
	        }
	    }
	    shared_ptr<Node>body = shared_ptr<Node>(move(node->right_index));
	    vars.back()[node->VAL] = ForFunction { 
			childs,
	        body,
			def,
	        is_sys
	    };
	    return AcceptValue{};
	}
	else if(node->KEY == ST_CALL) {
	    const string name = node->VAL;
	    vector<Value>ev_args;
	    for(const auto& child : node->children) {
	        Value ev_arg = evaluate(child.get());
	        if(holds_alternative<ErrorValue>(ev_arg)) { return ev_arg; }
	        ev_args.push_back(move(ev_arg));
	    }
	    if(name.rfind("__builtin_",0) == 0 && !is_sys) {
	        execute_error("dont have function",node);
            return ErrorValue{};
	    };
	    if(auto res = builtin_exec(name,ev_args,node,is_sys)) {
	    	return *res;
	    }
	    ForFunction* func_ref = nullptr;
	    bool found_func = false;
	    for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
	        auto find = it->find(name);
	        if(find != it->end()) {
	            if(auto* fn = get_if<ForFunction>(&find->second)) {
	                func_ref = fn;
	                found_func = true;
	                break;
	            }
	        }
	    }
	    if(!found_func) {
	        execute_error("not found function",node);
	        return ErrorValue{};
	    }
	    ForFunction func_c = *func_ref;
	    if(ev_args.size() > func_c.par_names.size()) {  
	    	execute_error("too many args in func",node);
	    	return ErrorValue{};  
		}
		unordered_map<string,Value>local;
		for(size_t i=0;i<ev_args.size();++i) {
			local[func_c.par_names[i]] = ev_args[i];
		}
		vars.push_back(move(local));
		if(ev_args.size() < func_c.par_names.size()) {
			for(size_t i = ev_args.size(); i < func_c.par_names.size();++i) {
				const string& parn = func_c.par_names[i];
				auto param = func_c.paramet[i];
				if(param != nullptr) {
					Value ev_d = evaluate(param.get());
					vars.back()[parn] = ev_d;
				}else {
					vars.pop_back();
					execute_error("missing argument '" + parn + "'",node);
					return ErrorValue{};
				}
			}
		}
		if(++calldepth > maxdepth) {
			vars.pop_back();
			execute_error("maximum call stack depth expected",node);
			calldepth--;
			return ErrorValue{};
		}
	    bool old_sys = is_sys;
	    if(func_c.is_system) {
    	    is_sys = true;
    	}
    	Value res = evaluate(func_c.body.get());
	    is_sys = old_sys;
	    vars.pop_back();
	    calldepth--;
	    if(auto* ret = get_if<shared_ptr<ReturnFunc>>(&res)) {
	        return move((*ret)->value);
	    }
	    return res;
	}
	else if(node->KEY == ST_INCLUDE) {
        string filename = node->VAL;
        using namespace filesystem;
        error_code ec;
        string abs_path = weakly_canonical(filename, ec).string();
        if(ec) abs_path = filename;
        ifstream file(abs_path);
        if(!file.is_open()) {
            execute_error("file dont open",node);
            return ErrorValue{};
        }
        string code((istreambuf_iterator<char>(file)),istreambuf_iterator<char>());
        Parser parser;
        LEX lexer;
        vector<Token> tokenize = lexer.tokenize(code);
        parser.setTokens(tokenize);
        unique_ptr<Node> tree = parser.parse_program();
        if (tree != nullptr) {
            evaluate(tree.get());
        }
        return AcceptValue{};
    }
    else if(node->KEY == ST_INCLUDE_LIBS) {
        string filename = node->VAL;
        if(filename.empty()) {
          cout<<"\033[1;31mE: file is empty()\033[0m"<<endl;
          return ErrorValue{};
        }
        string code;
        auto it = maplib.find(filename);
        if(it != maplib.end()) {
        	code = string(reinterpret_cast<const char*>(it->second.data),it->second.size);
        }
        else {
	        string home = "";
	        #if defined(_WIN32) || defined(_WIN64)
	        if(const char* win_home = getenv("USERPROFILE")) home = win_home;
	        #else
	        if(const char* unix_home = getenv("HOME")) home = unix_home;
	        #endif
	        filesystem::path sys_dir = filesystem::path(home) / "LemonenLang" / "libs" / filename;
	        filesystem::path local_dir = filename;
	        filesystem::path local_libs = filesystem::path("libs") / filename;
	        filesystem::path target_path;
	        if(filesystem::exists(sys_dir)) { target_path = sys_dir; }
	        else if(filesystem::exists(local_dir)) { target_path = local_dir; }
	        else if(filesystem::exists(local_libs)) { target_path = local_libs; }
	        else { execute_error("file not found " + filename,node); return ErrorValue{}; }
	        ifstream file(target_path);
	        if(!file.is_open()) {
	            execute_error("file dont open",node);
	            return ErrorValue{};
	        }
	        code = string((istreambuf_iterator<char>(file)),istreambuf_iterator<char>());
		}
        Parser parser;
        LEX lexer;
        vector<Token> tokenize = lexer.tokenize(code);
        parser.setTokens(tokenize);
        unique_ptr<Node> tree = parser.parse_program();
        if (tree != nullptr) {
            is_sys = true;
            evaluate(tree.get());
            is_sys = false;
        }
        return AcceptValue{};	    
    }
	else if(node->KEY == ST_ARRAY_PUSH) {
	    Value left = evaluate(node->left_index.get());
	    if(holds_alternative<ErrorValue>(left)) { return left; }
	    if(!holds_alternative<shared_ptr<ArrayValue>>(left)) { 
            execute_error("left expression != <shared_ptr<ArrayValue>>",node);
	        return ErrorValue{"E: left expression != <shared_ptr<ArrayValue>>"};
	    }
	    auto arr_pusher = get<shared_ptr<ArrayValue>>(left);
	    if(!arr_pusher) {
	        execute_error("expected expression node->left_index in lmpush",node);
	        return ErrorValue{"E: expected expression node->left_index in lmpush"};
	    }
	    Value right = evaluate(node->right_index.get());
	    if(holds_alternative<ErrorValue>(right)) { return right; }
	    arr_pusher->push(right);
	    return left;   
	}
	else if(node->KEY == ST_LEN) {
	    Value val = evaluate(node->right_index.get());
	    if(holds_alternative<ErrorValue>(val)) { return val; }
	    if(holds_alternative<string>(val)) {
	        string val_expr = get<string>(val);
	        return (double)utf8_len(val_expr);
	    }
	    if(holds_alternative<double>(val)) {
	        execute_error("you can't measure the length of numbers ",node);
	        return ErrorValue{"E: you can't measure the length of numbers"};
	    }
	    if(holds_alternative<bool>(val)) {
	        execute_error("you can't measure the length of bools",node);
	        return ErrorValue{"E: you can't measure the length of bools"};
	    }
	    if(holds_alternative<shared_ptr<ArrayValue>>(val)) {
	        auto expr = get<shared_ptr<ArrayValue>>(val);
	        return (double)expr->elements.size();
	    }
	    if(holds_alternative<shared_ptr<DictValue>>(val)) {
	        auto expr = get<shared_ptr<DictValue>>(val);
	        return (double)expr->dict_val.size();
	    }
	    return AcceptValue{};
	}
	else if(node->KEY == ST_TYPEOF) {
	    Value right = evaluate(node->right_index.get());
        if(holds_alternative<ErrorValue>(right)) { return string("ERR"); }
	    if(holds_alternative<double>(right)) {
	        return string("NUM");
	    }
	    if(holds_alternative<string>(right)) {
	        return string("STR");
	    }
	    if(holds_alternative<bool>(right)) {
	        return string("BOOL");
	    }
	    if(holds_alternative<shared_ptr<ArrayValue>>(right)) {
	        return string("ARR");
	    }
	    if(holds_alternative<shared_ptr<DictValue>>(right)) {
	    	return string("DICT");
	    }
	    if(holds_alternative<NullValue>(right)) {
	    	return string("NULL");
	    }
	    return AcceptValue{};
	}
	else if(node->KEY == ST_BREAK) {
	    return Breaker{};
	}
	else if(node->KEY == ST_CONTINUE) {
	    return Continuer{};
	}
	else if(node->KEY == ST_WHILE) {
	    if(!node->block_while) {
	        Value val = evaluate(node->left_index.get());
	        if(holds_alternative<ErrorValue>(val)) { return val; }
	        if(holds_alternative<NullValue>(val)) return false;	 
	        if(holds_alternative<bool>(val)) return get<bool>(val);
	        if(holds_alternative<double>(val)) return get<double>(val) != 0.0; 
	        return AcceptValue{};           
	    }
	    Value last_val;
	    while(true) {
	        Value val = evaluate(node->left_index.get());
	        if(holds_alternative<ErrorValue>(val)) { return val; }
	        if(holds_alternative<NullValue>(val)) return false;	 
	        if(holds_alternative<bool>(val)) {
	            if(!get<bool>(val)) break;
	        }
	        else if(holds_alternative<double>(val)) {
	            if(get<double>(val) == 0.0) break;
	        }
	        last_val = evaluate(node->block_while.get());
	        if(holds_alternative<ErrorValue>(last_val)) { return last_val; }
	        if(holds_alternative<Breaker>(last_val)) { last_val = AcceptValue{}; break; }
	        if(holds_alternative<Continuer>(last_val)) { last_val = AcceptValue{}; continue; }
	    }
	    return last_val;
	}
	else if(node->KEY == ST_PROGRAM) {
	    Value val = AcceptValue{};
	    for(const auto& child : node->children) {
	        val = evaluate(child.get());
	        if(holds_alternative<ErrorValue>(val)) { return val; }
	    }
	    return val;
	}
	else if(node->KEY == ST_NOT) {
	    Value right = evaluate(node->right_index.get());
	    if(holds_alternative<ErrorValue>(right)) { return right; }
	    bool var = true;
        if(holds_alternative<bool>(right)) {
            var = get<bool>(right);
        }
        else if(holds_alternative<NullValue>(right)) {
        	return true;
        }
        else if(holds_alternative<double>(right)) {
            var = (get<double>(right) != 0.0);
        }
        else if(holds_alternative<string>(right)) {
            var = !get<string>(right).empty();
        }
        else if(holds_alternative<shared_ptr<ArrayValue>>(right)) {
            auto arr = get<shared_ptr<ArrayValue>>(right);
            var = arr->elements.empty();
        }else {
            execute_error("unknown TTYPE for evaluate ST_NOT '!'",node);
            return ErrorValue{"E: unknown TTYPE for evaluate ST_NOT '!'"};
        }
        return !var;
	}
	else if(node->KEY == ST_ARRAY) {
		++arraydepth;
		if(arraydepth >= maxarrdepth) {
			execute_error("maximum limit of recursion arrays < arrays recursion",node);
			--arraydepth;
			return ErrorValue{};
		}
        auto arr = make_shared<ArrayValue>();
        for(const auto& element : node->children) {
            Value val = (evaluate(element.get()));
            if(holds_alternative<ErrorValue>(val)) { --arraydepth; return val;}
            arr->elements.push_back(move(val));
        }
        --arraydepth;
        return arr;
    }
    else if(node->KEY == ST_DICTIONARY) {
        auto dict = make_shared<DictValue>();
        for(size_t i = 0; i<node->children.size(); i+=2) {
            if(i+1 >= node->children.size()) {
                execute_error("expected odd match in dictionary",node);
                return ErrorValue{};
            }
            Value key = evaluate(node->children[i].get());
            Value value = evaluate(node->children[i+1].get());
            if(holds_alternative<ErrorValue>(key)) { return key; }
            if(holds_alternative<ErrorValue>(value)) { return value; }
            if(!holds_alternative<string>(key)) {
                execute_error("key is not ST_STRING,return UNKNOWN value",node);
                return ErrorValue{};
            }
            string getter = get<string>(key);
            dict->dict_val[getter] = move(value);
        }
        return dict;
    }
    else if(node->KEY == ST_BOOL) {
        if(node->VAL == "true") {
            Value val = true;
            if(holds_alternative<ErrorValue>(val)) { return val; }
            return val;
        }
        if(node->VAL == "false") {
            Value val = false;
            if(holds_alternative<ErrorValue>(val)) { return val; }
            return val;
        }
        return AcceptValue{};
    }
    else if(node->KEY == ST_INDEX) {
        Value left_val = evaluate(node->left_index.get());
        Value right_val = evaluate(node->right_index.get());
        if(holds_alternative<ErrorValue>(left_val)) { return left_val; }
        if(holds_alternative<ErrorValue>(right_val)) { return right_val; }        
        if(!holds_alternative<shared_ptr<ArrayValue>>(left_val) &&
        !holds_alternative<string>(left_val) && 
        !holds_alternative<shared_ptr<DictValue>>(left_val)){
           execute_error("E: dont have ST_ARRAY",node);
           return ErrorValue {"E: dont have ST_ARRAY"};
        }
        if(holds_alternative<shared_ptr<ArrayValue>>(left_val)) {
            if(!holds_alternative<double>(right_val)) {
                execute_error("dont have ST_INDEX in ST_ARRAY",node);
                return ErrorValue {"E: dont have ST_INDEX in ST_ARRAY"};
            }
            auto& left = get<shared_ptr<ArrayValue>>(left_val);
            double index_double = get<double>(right_val);
            if(index_double != (int)index_double) {
                execute_error("array index must be integer",node);
                return ErrorValue{"E: array index must be integer"};
            }
            int right = (int)index_double;
            if(right < 0 || (size_t)right >= left->elements.size()) {
                execute_error("ST_INDEX < 0 || ST_INDEX > ST_ARRAY.size()",node);
                return ErrorValue {"E: ST_INDEX < 0 || ST_INDEX > ST_ARRAY.size()"};
            }
            return left->elements[right];
        }
        if(holds_alternative<string>(left_val)) {
            if(!holds_alternative<double>(right_val)) {
                execute_error("dont have ST_INDEX in ST_ARRAY",node);
                return ErrorValue {"E: dont have ST_INDEX in ST_ARRAY"};
            }
            string left = get<string>(left_val);
            double index_double = get<double>(right_val);
            if(index_double != (int)index_double) {
                execute_error("string index must be integer",node);
                return ErrorValue{"E: string index must be integer"};
            }
            int right = (int)index_double;
            size_t byte_index = 0;
            int current_char_index = 0;
            size_t len = left.length();
            while(byte_index < len && current_char_index < right) {
            	unsigned char c = left[byte_index];
            	size_t char_len = 1;
            	if((c & 0x80) == 0) char_len =  1;
            	if((c & 0xE0) == 0xC0) char_len = 2;
            	if((c & 0xF0) == 0xE0) char_len = 3;
            	if((c & 0xF8) == 0xF0) char_len = 4;
            	byte_index += char_len;
            	current_char_index++;
            }
            if(right < 0 || (size_t)right >= left.length()) {
                execute_error("ST_INDEX < 0 || ST_INDEX > ST_STRING.length()",node);
                return ErrorValue {"E: ST_INDEX < 0 || ST_INDEX > ST_INDEX.length()"};
            }
            unsigned char c = left[byte_index];
            size_t char_len = 1;
            if((c & 0x80) == 0) char_len =  1;
            if((c & 0xE0) == 0xC0) char_len = 2;
            if((c & 0xF0) == 0xE0) char_len = 3;
            if((c & 0xF8) == 0xF0) char_len = 4;
            return left.substr(byte_index,char_len);
        }
        if(holds_alternative<shared_ptr<DictValue>>(left_val)) {
            if(!holds_alternative<string>(right_val)) {
                execute_error("dont have ST_INDEX in ST_DICTIONARY",node);
                return ErrorValue {"E: dont have ST_INDEX in ST_DICTIONARY"};
            }
            auto value = get<shared_ptr<DictValue>>(left_val);
            string key = get<string>(right_val);
            auto finder = value->dict_val.find(key);
            if(finder != value->dict_val.end()) {
                return finder->second;
            }else {
                return ErrorValue{"E: ST_INDEX returning nullptr"};
            }
        }
        return AcceptValue{};
    }
    else if(node->KEY == ST_STRING) {
        return node->VAL;
    }
	else if(node->KEY == ST_VARIABLE) {
		const string name = node->VAL;
		for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
		    auto find = it->find(name);
		    if(find != it->end()) {
		        return find->second;
		    }
		}
		execute_error("Variable not found",node);
		return ErrorValue {"E: Variable not found"};
	}
	else if(node->KEY == ST_BOOLEA_OPERATOR) { 
        Value left_val = evaluate(node->left_index.get());
        Value right_val = evaluate(node->right_index.get());
        if(holds_alternative<ErrorValue>(right_val)) {return right_val; }
        if(holds_alternative<ErrorValue>(left_val)) {return left_val;}
        bool getter;
        if(holds_alternative<double>(left_val)) getter = (bool)(get<double>(left_val) != 0.0);
        else if(holds_alternative<bool>(left_val)) getter = get<bool>(left_val);
        else if(holds_alternative<NullValue>(left_val)) getter = false;
        else {
        	execute_error("unknown data-type on left arg",node);
        	return ErrorValue{};
        }
        bool getter_r;
        if(holds_alternative<bool>(right_val)) getter_r = get<bool>(right_val);
        else if(holds_alternative<double>(right_val)) getter_r = (bool)(get<double>(right_val) != 0);
        else if(holds_alternative<NullValue>(right_val)) getter_r = false;
        else {
        	execute_error("unknown data-type on right arg",node);
        	return ErrorValue{};
        }
        if(node->VAL == "&&") {
        	if(!getter) return false;
        	else {
        		if(!getter_r) return false;
        		else return true;
        	}
        }
        else if(node->VAL == "||") {
        	if(getter || getter_r) return true;
        	else return false;
        }
        else {
        	execute_error("unknown boolea operator in conditions",node);
        	return ErrorValue{};
        }
        return AcceptValue{};
	}
	else if(node->KEY == ST_LOGIC_OPERATOR) {
        Value left_val = evaluate(node->left_index.get());
     	Value right_val = evaluate(node->right_index.get());
     	if(holds_alternative<ErrorValue>(left_val)) { return left_val; }
     	if(holds_alternative<ErrorValue>(right_val)) { return right_val; }
     	if(holds_alternative<string>(left_val) && holds_alternative<string>(right_val)) {
     	    string left = get<string>(left_val);
     	    string right = get<string>(right_val);
     	    string log_op = node->VAL;
     	    if(log_op == "!=") {  return (left != right) ? 1.0 : 0.0; } 
     	    else if(log_op == "==") { return (left == right) ? 1.0 : 0.0; }
     	    execute_error("unknown logic operator",node);
     	    return ErrorValue {"E: unknown logic operator"};   
     	}
     	if(holds_alternative<NullValue>(left_val) && holds_alternative<NullValue>(right_val)) {
     		string log_op = node->VAL;
     		if(log_op == "==") { 
     			return (double)true; 
     		}else {
     			return (double)false;
     		} 
     	}
     	if(holds_alternative<bool>(left_val) && holds_alternative<bool>(right_val)) {
     	    bool left = get<bool>(left_val);
     	    bool right = get<bool>(right_val);
     	    string log_op = node->VAL;
     	    if(log_op == "!=") { return left != right; }
     	    else if(log_op == "==") { return left == right; }
     	    execute_error("unknown logic operator",node);
     	    return ErrorValue {"E: unknown logic operator"};
     	}
     	if(holds_alternative<shared_ptr<ArrayValue>>(left_val) && 
     	holds_alternative<shared_ptr<ArrayValue>>(right_val) ) {
     	auto left = get<shared_ptr<ArrayValue>>(left_val);
     	auto right = get<shared_ptr<ArrayValue>>(right_val);
     	string log_op = node->VAL;
     	    if(log_op != "!=" && log_op != "==") {
     	        execute_error("unknown logic operator",node);
     	        return ErrorValue{"E: unknown logic operator"};
     	    }
         	if(left->elements.size() != right->elements.size()) {
                return(log_op == "!=") ? 1.0 : 0.0;
         	}
         	bool equals = true;
     	    for(size_t i = 0; i < left->elements.size(); ++i) {
     	       if(left->elements.at(i) != right->elements.at(i)) {
     	            equals = false;
     	            break;
                }
            }
            if(log_op == "==") {
                return equals ? 1.0 : 0.0;
            }else {
                return equals ? 0.0 : 1.0;
            }
     	}
     	if(holds_alternative<double>(left_val) && holds_alternative<double>(right_val)) {
             double left = get<double>(left_val);
             double right = get<double>(right_val);
             string log_op = node->VAL;
             if(log_op == ">") { double mo = left > right; return mo; }
             else if(log_op == "<") { double mo = left < right; return mo; } 
             else if(log_op == ">=") { double mo = left >= right; return mo; } 
             else if(log_op == "<=") { double mo = left <= right; return mo; } 
             else if(log_op == "!=") { double mo = left != right; return mo; } 
             else if(log_op == "==") { double mo = left == right; return mo; }
             execute_error("unknown logic operator",node);           
             return ErrorValue {"E: unknown logic operator"};
        }
        string log_op = node->VAL;
        if(log_op == "==") {
        	return 0.0;
        }
        else if(log_op == "!=") {
        	return 1.0;
        }
        execute_error("logic operator return unknown TTYPE or comparison",node);           
        return ErrorValue {"logic operator return unknown TTYPE or comparison"};
	}
	else if(node->KEY == ST_OPERATOR) {
		Value left_val = evaluate(node->left_index.get());
		Value right_val = evaluate(node->right_index.get());
		string op = node->VAL;
		if(holds_alternative<ErrorValue>(left_val)) { return left_val; }
		if(holds_alternative<ErrorValue>(right_val)) { return right_val; }
		if(holds_alternative<double>(left_val) && holds_alternative<double>(right_val)) {
	        double left = get<double>(left_val);
	        double right = get<double>(right_val);
	        if(left >= pow(10,309) || right >= pow(10,309)) { 
	        	execute_error("left or right number out of range",node); 
	        	return ErrorValue{}; 
        	}
			if(op == "+") {
        		double mo = left + right; return mo; 
			}
			else if(op == "-") { double mo = left - right; return mo; }
			else if(op == "/") {
				if(right != 0) {
					double mo = left / right;  return mo; 
				}
				else {
				    execute_error("cannot be divided by zero",node);
					return ErrorValue{"E: cannot be divided by zero"};
				}
			}				
			else if(op == "*") { double mo = left * right;  return mo;  }
			else if(op == "%") { 
			    if(right != 0) {
			        double mo = fmod(left,right); return mo; 
			    }else {
			        execute_error("cannot be divided by zero",node);
	  				return ErrorValue{"E: cannot be divided by zero"};    
			    }
			}
		}
		if(holds_alternative<shared_ptr<DictValue>>(left_val) || holds_alternative<shared_ptr<DictValue>>(right_val)) {
			if(op == "+") {
				if(holds_alternative<shared_ptr<DictValue>>(left_val) && holds_alternative<shared_ptr<DictValue>>(right_val)) {
					auto left = get<shared_ptr<DictValue>>(left_val);
					auto right = get<shared_ptr<DictValue>>(right_val);
					auto res = make_shared<DictValue>();
					res->dict_val = left->dict_val;
					for(const auto& pair : right->dict_val) {
						res->dict_val[pair.first] = pair.second;
					}
					return res;
				}else {
					execute_error("unknown data-type for dictionary concatenation",node);
					return ErrorValue{};
				}
			}
			else {
				execute_error("unknown operator for dictionary",node);
				return ErrorValue{};
			}
		}
		if(holds_alternative<shared_ptr<ArrayValue>>(left_val) || holds_alternative<shared_ptr<ArrayValue>>(right_val)) {
			if(op == "+") {
				if(holds_alternative<shared_ptr<ArrayValue>>(left_val) && holds_alternative<shared_ptr<ArrayValue>>(right_val)) {
					auto left = get<shared_ptr<ArrayValue>>(left_val);
					auto right = get<shared_ptr<ArrayValue>>(right_val);
					auto res = make_shared<ArrayValue>();
					res->elements.reserve(left->elements.size() + right->elements.size());
					res->elements.insert(res->elements.end(),left->elements.begin(),left->elements.end());
					res->elements.insert(res->elements.end(),right->elements.begin(),right->elements.end());
					return res;
				}else {
					execute_error("expected unknown data-type for arrays concatenation",node);
					return ErrorValue{};
				}
			}
			else if(op == "*") {
				if(holds_alternative<double>(left_val) && holds_alternative<shared_ptr<ArrayValue>>(right_val)) {
					auto right = get<shared_ptr<ArrayValue>>(right_val);
					double left = get<double>(left_val);
					if(isnan(left)) {
						execute_error("left element is NaN",node);
						return ErrorValue{};
					}
					if(isinf(left)) {
						execute_error("left element is inf",node);
						return ErrorValue{};
					}
					if(left <= 0) {
						return make_shared<ArrayValue>();
					}
					if(left == 1) {
						return right;
					}
					size_t count = static_cast<size_t>(left);
					if(count * right->elements.size() > 1000000) {
						execute_error("right->elements.size() > 1000000",node);
						return ErrorValue{};
					}
					auto res = make_shared<ArrayValue>();
					unsigned int i = 0;
					res->elements.reserve(right->elements.size() * count);
					while(i < count) {
						res->elements.insert(res->elements.end(),right->elements.begin(),right->elements.end());
						i++;
					}
					return res;
				}
				if(holds_alternative<shared_ptr<ArrayValue>>(left_val) && holds_alternative<double>(right_val)) {
					double right = get<double>(right_val);
					auto left = get<shared_ptr<ArrayValue>>(left_val);
					if(isnan(right)) {
						execute_error("left element is NaN",node);
						return ErrorValue{};
					}
					if(isinf(right)) {
						execute_error("left element is inf",node);
						return ErrorValue{};
					}
					if(right <= 0) {
						return make_shared<ArrayValue>();
					}
					if(right == 1) {
						return left;
					}
					size_t count = static_cast<size_t>(right);
					if(count * left->elements.size() > 1000000) {
						execute_error("left->elements.size() > 1000000",node);
						return ErrorValue{};
					}
					auto res = make_shared<ArrayValue>();
					unsigned int i = 0;
					res->elements.reserve(left->elements.size() * count);
					while(i < count) {
						res->elements.insert(res->elements.end(),left->elements.begin(),left->elements.end());
						i++;
					}
					return res;
				}else {
					execute_error("unknown data-type for arrays multiplication",node);
					return ErrorValue{};
				}
			}else {
				execute_error("unknown operator for array",node);
				return ErrorValue{};
			}
		}
		if(holds_alternative<string>(left_val) || holds_alternative<string>(right_val)) {
			if(op == "+") {
				if(holds_alternative<string>(left_val) && holds_alternative<string>(right_val)) {
					string left = get<string>(left_val);
					string right = get<string>(right_val);
					string res = left + right; 
					return res;
				}
				else {
					execute_error("expected unknown data-type for string concatenation",node);
					return ErrorValue{};
				}
			}
			else if(op == "*") {
				if(holds_alternative<double>(left_val) && holds_alternative<string>(right_val)) {
					string right = get<string>(right_val);
					double left = get<double>(left_val);
					if(isnan(left)) {
						execute_error("left element is NaN",node);
						return ErrorValue{};
					}
					if(isinf(left)) {
						execute_error("left element is inf",node);
						return ErrorValue{};
					}
					if(left > 1000000) {
						execute_error("expected limit violation,max: 1.000.000",node);
						return ErrorValue{};
					}
					if(left <= 0) {
						return "";
					}
					if(left == 1) {
						return right;
					}
					size_t count = static_cast<size_t>(left); 
					string res = "";
					unsigned int i = 0;
					while(i < count) {
						res = res + right;
						i++; 
					}
					return res;
				}
				else if(holds_alternative<string>(left_val) && holds_alternative<double>(right_val)) {
					string left = get<string>(left_val);
					double right = get<double>(right_val);
					if(isnan(right)) {
						execute_error("right element is NaN",node);
						return ErrorValue{};
					}
					if(isinf(right)) {
						execute_error("right element is inf",node);
						return ErrorValue{};
					}
					if(right > 1000000) {
						execute_error("expected limit violation,max: 1.000.000",node);
						return ErrorValue{};
					}
					if(right <= 0) {
						return "";
					}
					if(right == 1) {
						return left;
					}
					size_t count = static_cast<size_t>(right); 
					string res = "";
					unsigned int i = 0;
					while(i < count) {
						res = res + left;
						i++; 
					}
					return res;
				}else {
					execute_error("unknown data-type for string multiplication",node);
					return ErrorValue{};
				}
			}else {
				execute_error("unknown operation for string",node);
				return ErrorValue{};
			}
		}
	}
	else if(node->KEY == ST_ASSIGNMENT) {
		bool found = false;
        if(node->right_children.empty()) {
            execute_error("right_elements is empty()",node);
            return ErrorValue{};
        }
        vector<Value>right_values;
        right_values.reserve(node->right_children.size());
        for(const auto& child : node->right_children) {
            Value res = evaluate(child.get());
            if(holds_alternative<ErrorValue>(res)) { return res; };
            right_values.push_back(move(res));
        }
        if(node->children.size() == 1 && right_values.size() > 1) {
        	found = false;
            string res = "";
            for(const Value& ev : right_values) {
                if(holds_alternative<string>(ev)) {
                    res += get<string>(ev);
                }
                if(holds_alternative<double>(ev)) { 
                    double num = get<double>(ev);
                    if(fmod(num, 1.0) == 0.0) {
                        res += to_string(static_cast<long long>(num));
                    } else {
                        res += to_string(num);
                    }
                }
                if(holds_alternative<bool>(ev)) {
                    res += (get<bool>(ev) ? "true" : "false");
                }
                if(holds_alternative<shared_ptr<ArrayValue>>(ev)) {
                    string arr = "[";
                    auto getter = get<shared_ptr<ArrayValue>>(ev);
                    for(unsigned i = 0; i < getter->elements.size(); ++i) {
                        Value item = getter->elements[i];
                        if(holds_alternative<string>(item)) {
                            arr += get<string>(item);
                        }
                        if(holds_alternative<double>(item)) {
                            double num = get<double>(item);
                            if(fmod(num, 1.0) == 0.0) {
                                arr += to_string(static_cast<long long>(num));
                            } else {
                                arr += to_string(num);
                            }
                        }
                        if(holds_alternative<bool>(item)) {
                            arr += (get<bool>(item) ? "true" : "false");
                        }
                        if(i + 1 <getter->elements.size()) {
                            arr += ", ";
                        }
                    }
                    arr += "]";
                    res += arr;
                }
            }
            const string result = node->children[0]->VAL;
            for(auto i = vars.rbegin(); i != vars.rend(); ++i) {
            	auto find = i->find(result);
            	if(find != i->end()) {
            		find->second = res;
            		found = true;
            		break;
            	}
            }
            if(!found) vars.back()[result] = res;
        }
        else if(node->children.size() == right_values.size()) {
            for(unsigned i = 0; i < node->children.size(); i++) {
            	found = false;
                if(node->children[i]->KEY == ST_VARIABLE) {
                    string name = node->children[i]->VAL;
                    for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
                    	auto find = it->find(name);
                    	if(find != it->end()) {
                    		find->second = move(right_values[i]);
                    		found = true;
                    		break;
                    	}
                    }
                    if(!found) vars.back()[name] = move(right_values[i]);
                }
                if(node->children[i]->KEY == ST_INDEX) {
					index_complete(node->children[i].get(), right_values[i] , node);
                }
            }
        }
        else if(node->children.size() > 1 && right_values.size() == 1) {
            Value expr = move(right_values[0]);
            for(const auto& child : node->children) {
            	found = false;
                const string name = child->VAL;
                for(auto it = vars.rbegin(); it != vars.rend(); ++it) {
                	auto find = it->find(name);
                	if(find != it->end()) {
                		find->second = expr;
                		found = true;
                		break;
                	}
                }
                if(!found) vars.back()[name] = expr;
            }
        }
        else {
            execute_error("node->children is empty()",node);
            return ErrorValue {"E: node->children is empty()"};
        }
        return AcceptValue{};
    }
    else if(node->KEY == ST_IF) {
        Value cond_val = evaluate(node->left_index.get());
        if(holds_alternative<ErrorValue>(cond_val)) { return cond_val; }
        bool is_condition = true;
        if(holds_alternative<double>(cond_val)) {
            is_condition = (get<double>(cond_val) != 0.0 );
        }
        else if(holds_alternative<NullValue>(cond_val)) {
        	is_condition = false;
        }
        else if(holds_alternative<bool>(cond_val)) {
            is_condition = get<bool>(cond_val);
        }
        else {    
            execute_error("TTYPE return value does not is equal to TTYPE::NUMBER or bool",node);
            return ErrorValue{"E: TTYPE return value does not is equal to TTYPE::NUMBER or bool"};
        }
        if(is_condition) {
            if(node->if_index) {
                return evaluate(node->if_index.get());
            }
        }else {
            if(node->else_index) {
                return evaluate(node->else_index.get());
            }
        }
        return AcceptValue{};
    }
    else if(node->KEY == ST_STOD) {
        Value expr = evaluate(node->right_index.get());
        if(holds_alternative<string>(expr)) {
            try{
                string prompt = get<string>(expr);
                if(prompt.empty()) {
                    return expr;
                }
                double convert = stod(prompt);
                return convert;
            }catch(...) {
                return expr;
            }
        }
        if(holds_alternative<double>(expr)) {return expr;} 
        return expr;
    }    
    else if(node->KEY == ST_INPUT) {
        string prompt = "";
        string input;
        if(node->right_index != nullptr) {
            Value prompt_val = evaluate(node->right_index.get());
            if(holds_alternative<ErrorValue>(prompt_val)) { return prompt_val; }
            if(holds_alternative<string>(prompt_val)) {
                prompt = get<string>(prompt_val);
            }
            else if(holds_alternative<double>(prompt_val)) {
                prompt = format("{:g}", get<double>(prompt_val));
            }
        }
        cout << flush;
        #if defined(__linux__) || defined(__APPLE__)
        fflush(stdout);
        char* input_ptr = readline(prompt.c_str());
        if(input_ptr == nullptr) {
            execute_error("input interrupted",node);
            return ErrorValue{"E: input interrupted"};
        }
        input = input_ptr;
        free(input_ptr);
        #elif defined(_WIN32) || defined(_WIN64)
        if(!prompt.empty()) {
            cout<<prompt<<flush;
        }
        if(!getline(cin,input)) {
            execute_error("input interrupted",node); 
            return ErrorValue{};
        };
        #else
        #error "unknown platform"
        #endif
        return input; 
    }
	else if(node->KEY == ST_PRINT) {
	    for(size_t i = 0 ; i < node->children.size(); ++i) {
    	    Value val = evaluate(node->children[i].get());
            if(holds_alternative<ErrorValue>(val)) { return val ; }
    	    print_array(val);
        }
        cout<<endl;
        return AcceptValue{};
	}
	else {
	    execute_error("unknown Value Parser::evaluate() type",node);
		return ErrorValue{"E: unknown Value Parser::evaluate() type"};
	} 
	return ErrorValue{"C.E: evaluate() return critical error"};
}
string interpreter::to_string_val(const Value& right) {
	stackover_killer killerv2;
	if(CALLS >= MAXCALLS) {
		return "STACK OVERFLOW BRO";
	}
	if(holds_alternative<string>(right)) {
		string getter = get<string>(right);
		return getter;
	}
	if(holds_alternative<bool>(right)) {
		bool getter = get<bool>(right);
		return getter ? "true" : "false";
	}
	if(holds_alternative<double>(right)) {
		double getter = get<double>(right);
		if(getter ==  static_cast<long long>(getter)) {
			return to_string(static_cast<long long>(getter));
		}
		return to_string(getter);
	}
	if(holds_alternative<shared_ptr<ArrayValue>>(right)) {
		auto getter = get<shared_ptr<ArrayValue>>(right);
		if(!getter) return "[]";
		string res = "[";
		for(size_t i = 0; i < getter->elements.size(); ++i) {
			res += to_string_val(getter->elements[i]);
			if(i + 1 < getter->elements.size()) res += ", ";
		}
		return res + "]";
	}
	if(holds_alternative<shared_ptr<DictValue>>(right)) {
		auto dict = get<shared_ptr<DictValue>>(right);
		if(!dict) return "{}";
		string res = "{";
		size_t i = 0;
		for(const auto& [k,v] : dict->dict_val) {
			res += "\"" + k + "\": " + to_string_val(v);
			if(++i < dict->dict_val.size()) res += ", ";
		}
		return res + "}";
	}
	return "unknown data-type in lmtos func";
}
Value interpreter::index_complete(Node* target_node, Value new_value , Node* parent) {
	Value target = evaluate(target_node->left_index.get());
	Value index = evaluate(target_node->right_index.get());
	if(holds_alternative<ErrorValue>(target)) return target;
	if(holds_alternative<ErrorValue>(index)) return index;
	if(holds_alternative<shared_ptr<ArrayValue>>(target)) {
	    auto getter = get<shared_ptr<ArrayValue>>(target);
	    double idx_d = get<double>(index);
	    if(idx_d < 0) {
	        execute_error("index in array < 0",parent);
	        return ErrorValue{};
	    }
	    size_t idx = static_cast<size_t>(idx_d);
	    if(idx < getter->elements.size()) {
	        getter->elements[idx] = move(new_value);   
	    }else {
	        execute_error("ST_INDEX > ARRAY.SIZE()",parent);
	        return ErrorValue{};
	    }
	}else if(holds_alternative<shared_ptr<DictValue>>(target)) {
	    if(!holds_alternative<string>(index)) {
	        execute_error("index is not string,return unknown value",parent);
	        return ErrorValue{};
	    }
	    auto get_target = get<shared_ptr<DictValue>>(target);
	    string get_index = get<string>(index);
	    get_target->dict_val[get_index] = move(new_value);
	}else {
	    execute_error("this is not correct type for ST_INDEX",parent);
	    return ErrorValue{};
	}
	return AcceptValue{};
}
