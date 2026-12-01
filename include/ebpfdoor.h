#pragma once

#include "config.h"

#include <stdint.h>

typedef enum _PROTOCOL {
    TCP     = 0x100,
    UDP     = 0x101,
    ICMP    = 0x102,
    HTTP    = 0x103
} PROTOCOL;

extern char **environ;
extern int current_pid;