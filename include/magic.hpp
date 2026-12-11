#pragma once

#include "config.hpp"
#include <arpa/inet.h>
#include <cstdint>

enum COMMAND : uint32_t {
    SHELL   = 0x010,    // Reverse Shell
    CLOSE   = 0x020,    // Exit
    SLEEP   = 0x030,    // Sleep
    ALIVE   = 0x040,    // Ping
    SYNCR   = 0x060,    // Sync Seed for srand
};

#pragma pack(push, 1)
struct magic_packet {
    COMMAND         cmd;
    int             param_1;
    unsigned int    param_2;
    unsigned short  param_3;
    unsigned long   param_4;
    uint32_t        param_5;
    char            param_6[MAX_CMD_LEN];
    char            password[14];
} __attribute__((packed));
#pragma pack(pop)

static_assert(sizeof(COMMAND) == 4, "COMMAND size");
static_assert(sizeof(magic_packet) == 26 + MAX_CMD_LEN + 14, "magic_packet size");
static_assert(offsetof(magic_packet, cmd)     == 0,  "cmd");
static_assert(offsetof(magic_packet, param_1) == 4,  "p1");
static_assert(offsetof(magic_packet, param_2) == 8,  "p2");
static_assert(offsetof(magic_packet, param_3) == 12, "p3");
static_assert(offsetof(magic_packet, param_4) == 14, "p4");
static_assert(offsetof(magic_packet, param_5) == 22, "p5");
static_assert(offsetof(magic_packet, param_6) == 26, "p6");