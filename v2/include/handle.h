#pragma once

typedef enum _PROTOCOL {
    IPV4    = 0x010,
    IPV6    = 0x011,
    TCP     = 0x100,
    UDP     = 0x101,
    ICMP    = 0x102,
    HTTP    = 0x103
} PROTOCOL;

typedef struct _magic_packet {
    
} magic_packet;

void bpf_handle();