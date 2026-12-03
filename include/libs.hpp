#pragma once
#include <iostream>
#include <vector>
#include <optional>
#include <unordered_map>
#include "interpreter.hpp"
#include "ast.hpp"
std::string execute_error(const std::string, Node* node);
std::optional<Value>builtin_exec(const std::string & name,const std::vector<Value>& args,Node* node,bool is_sys);
using LibExecFunc = std::optional<Value> (*)(const std::string&,const std::vector<Value>&,Node*,bool);
std::vector<LibExecFunc>& get_res_libs();

struct emblibs {
	const unsigned char* data;
	size_t size;
};
extern const std::unordered_map<std::string,emblibs>maplib;
