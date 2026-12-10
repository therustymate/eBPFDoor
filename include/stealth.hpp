#pragma once

#include <time.h>

int set_process_name(int argc, char** argv, std::string new_name);
int set_custom_time(char* file, time_t new_atime, time_t new_mtime);
int exec_on_temp(char* self_path, std::string temp_name);