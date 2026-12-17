#include "../../include/libs.hpp"
#include "../../include/interpreter.hpp"
#include <chrono>
#include <thread>
using namespace std;
#define execute_error(msg,node) interpreter::execute_error(msg,node)
int64_t time_gettime(string getstr) {
	if(getstr != "") {
		auto nowtime = chrono::system_clock::now();
		auto seconds = chrono::duration_cast<chrono::seconds>(nowtime.time_since_epoch()).count();
		if(getstr == "ns")seconds = chrono::duration_cast<chrono::nanoseconds>(nowtime.time_since_epoch()).count();
		else if(getstr == "ms")seconds = chrono::duration_cast<chrono::milliseconds>(nowtime.time_since_epoch()).count();										
		else if(getstr == "s")seconds = chrono::duration_cast<chrono::seconds>(nowtime.time_since_epoch()).count();
		return seconds;
	}
	return 0;
}
static uint32_t seed = time_gettime("s");
uint32_t next_raw() {
    seed = (uint64_t(16807) * seed) % 2147483647; 
	return seed;
}
string to_string_val(const Value& right) {
	if(holds_alternative<string>(right)) return get<string>(right);
	if(holds_alternative<bool>(right)) return get<bool>(right) ? "true" : "false";
	if(holds_alternative<double>(right)) {
		double getter = get<double>(right);
		if(getter == static_cast<long long>(getter)) return to_string(static_cast<long long>(getter));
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
optional<Value>builtin_randomreg(const string& name,const vector<Value>& ev_args,Node* node,bool is_sys) {
	if(name == "__builtin_rndrand") {
		if(ev_args.size() == 2) {
			if(holds_alternative<double>(ev_args[0]) && holds_alternative<double>(ev_args[1])) {
				int64_t min_val = static_cast<int64_t>(get<double>(ev_args[0]));
				int64_t max_val = static_cast<int64_t>(get<double>(ev_args[1]));
			    int64_t span = (max_val - min_val) + 1;
			    int64_t raw = next_raw();
			    if(raw < 0) {
			        raw = 0 - raw;
			    }
			    return double(min_val + (raw % span));
			}
	    }else {
	    	execute_error("need a two arguments in randint func",node);
	    	return ErrorValue{};
	    }
	}
	if(name == "__builtin_rndchoice") {
		if(ev_args.size() == 1 && holds_alternative<shared_ptr<ArrayValue>>(ev_args[0])) {
			auto arr = get<shared_ptr<ArrayValue>>(ev_args[0]);
			if(arr->elements.empty()) {
				execute_error("array value is null",node);
				return ErrorValue{};
			}
			size_t idx = next_raw() % arr->elements.size();
		    return arr->elements[idx];
	    }else {
	    	execute_error("need one argument with array value",node);
	    	return ErrorValue{};
	    }
	}
	if(name == "__builtin_rndchoices") {
		if(ev_args.size() == 2 && holds_alternative<shared_ptr<ArrayValue>>(ev_args[0]) &&
		holds_alternative<double>(ev_args[1])) {
			auto arr = get<shared_ptr<ArrayValue>>(ev_args[0]);
			int iters = static_cast<int>(get<double>(ev_args[1]));
			if(arr->elements.empty()) {
				execute_error("arr is empty",node);
				return ErrorValue{};
			}
			string res;
			for(int i = 0;i < iters; ++i) {
				size_t idx = next_raw() % arr->elements.size();
				if(i > 0) res += " ";
				res += to_string_val(arr->elements[idx]);
			}
			return res;
		}else {
	    	execute_error("need two argument with array value and number",node);
	    	return ErrorValue{};
	    } 
	}
	if(name == "__builtin_rndwchoices") {
		if(ev_args.size() == 2 && holds_alternative<shared_ptr<ArrayValue>>(ev_args[0]) &&
		holds_alternative<shared_ptr<ArrayValue>>(ev_args[1])) {
			auto arr = get<shared_ptr<ArrayValue>>(ev_args[0]);
			auto iters = get<shared_ptr<ArrayValue>>(ev_args[1]);
			if(!arr || !iters) {
				execute_error("array or weights return null value",node);
				return ErrorValue{};
			}
			if(arr->elements.empty() || iters->elements.empty()) {
				execute_error("arr is empty",node);
				return ErrorValue{};
			}	
			if(arr->elements.size() != iters->elements.size()) {
				execute_error("array values != weight values",node);
				return ErrorValue{};
			}
			double total = 0;
			for(auto& i : iters->elements) {
				total += get<double>(i);
			}
			double rnd = ((double)next_raw() / 2147483647) * total;
			for(size_t i = 0;i < iters->elements.size();i++) {
				double w = get<double>(iters->elements[i]);
				if(rnd < w) return arr->elements[i];
				rnd -= w;
			}
		}else {
	    	execute_error("need two argument with array values",node);
	    	return ErrorValue{};
	    } 
	}
	return nullopt;
}
struct randomreg {
	randomreg() {
		get_res_libs().push_back(builtin_randomreg);
	}
};
static randomreg randomlibreg;
