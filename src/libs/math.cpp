#include <iostream>
#include <optional>
#include <cmath>
#include "../../include/libs.hpp"
#define execute_error(msg,node) interpreter::execute_error(msg,node)
using namespace std;
optional<Value>builtin_math(const string& name,const vector<Value>& ev_args,Node* node,bool is_sys) {
	if(name == "__builtin_nan") {
		return double(nan(""));
	}
	if(name == "__builtin_sqrt") {
		if(ev_args.size() == 1) {
			if(holds_alternative<double>(ev_args[0])) {
				return sqrt(get<double>(ev_args[0]));
			}
		}
		return AcceptValue{};
	}
	if(name == "__builtin_fibonacci") {
		if(ev_args.size() == 1) {
			if(holds_alternative<double>(ev_args[0])) {
				double n = get<double>(ev_args[0]);
				if(n <= 0) return 0.0;
				if(n == 1) return 1.0;
				double a = 0;
				double b = 1;
				double c = 0;
				for(size_t i = 2; i <= n; i++) {
					c = a + b;
					a = b;
					b = c;
				}
				return c;
			}else {
				execute_error("need a num data-type on fibonacci function",node);
				return ErrorValue{};
			}
		}else {
			execute_error("need one argument in fibonacci",node);
			return ErrorValue{};
		}
		return AcceptValue{};
	}
	if(name == "__builtin_pownum") {
		if(ev_args.size() == 2 && holds_alternative<double>(ev_args[0]) 
		&& holds_alternative<double>(ev_args[1])) {
			return pow(get<double>(ev_args[0]),get<double>(ev_args[1]));
		}else {
			execute_error("for degree need a two nums",node);
			return ErrorValue{};
		}
		return AcceptValue{};
	}
	return nullopt;
}
struct mathlibreg {
	mathlibreg() {
		get_res_libs().push_back(builtin_math);
	}
};
static mathlibreg mathlib;
