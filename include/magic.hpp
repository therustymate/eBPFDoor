#pragma once

#include "config.hpp"
#include <arpa/inet.h>
#include <cstdint>

enum COMMAND : uint16_t {
    SHELL   = 0x010,    // Reverse Shell
    CLOSE   = 0x020,    // Exit
    SLEEP   = 0x030,    // Sleep
    ALIVE   = 0x040,    // Ping
    SYNCR   = 0x060,    // Sync Seed for srand
};

struct magic_packet {
    COMMAND         cmd;
    int             param_1;
    unsigned int    param_2;
    unsigned short  param_3;
    unsigned long   param_4;
    uint32_t        param_5;
    char            param_6[MAX_CMD_LEN];
} __attribute__((packed));