#pragma once

#define MAXENV 256
#define ENVLEN 256

#define __SID ('S' << 8)
#define I_PUSH (__SID | 2)

#define BUF 32768
#define ECHAR 0x0b

int spawn_tty(int sock);