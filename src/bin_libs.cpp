#include "../include/libs.hpp"
#include "../include/libs/string_lib.h"
#include "../include/libs/system_lib.h"
#include "../include/libs/file_lib.h"
#include "../include/libs/random_lib.h"
#include "../include/libs/lmngui_lib.h"
#include "../include/libs/ansi_lib.h"
#include "../include/libs/math_lib.h"
#include "../include/libs/time_lib.h"
using namespace std;
const unordered_map<string,emblibs>maplib = {
	{"string",{______libs_string,______libs_string_len}},
	{"math",{______libs_math,______libs_math_len}},
	{"system",{______libs_system,______libs_system_len}},
	{"time",{______libs_time,______libs_time_len}},
	{"ansi",{______libs_ansi,______libs_ansi_len}},
	{"random",{______libs_random,______libs_random_len}},
	{"file",{______libs_file,______libs_file_len}},
	{"lmngui",{______libs_lmngui,______libs_lmngui_len}},
	{"random",{______libs_random,______libs_random_len}}	
};
