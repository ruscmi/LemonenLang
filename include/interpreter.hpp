#pragma once
#include <unordered_map>
#include <string>
#include "ast.hpp"
#include "libs.hpp"
#include <unordered_set>
 static int CALLS = 0;
const int MAXCALLS = 500;
class interpreter {
private:
    std::vector<std::unordered_map<std::string,Value>> vars;
    bool is_sys = false;
public:
	inline static bool mode = false;
	inline static std::string code_error;
    static std::string execute_error(const std::string& msg,Node* node);
    interpreter() {
        vars.push_back({});
    }
    ~interpreter() {
    	vars.clear();
    }
    Value evaluate(Node* node);
    Value index_complete(Node* target_node, Value new_value , Node* parent);
    std::string to_string_val(const Value& right);
};
class stackover_killer {
	public:
		stackover_killer() {
			++CALLS;
		}
		~stackover_killer() {
			--CALLS;
		}
};
