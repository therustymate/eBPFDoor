#include "ebpfdoor.h"
#include "packet.h"

#include <stddef.h>
#include <linux/filter.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ip_icmp.h>
#include <linux/if_ether.h>
#include <unistd.h>
#include <string.h>


/*
 * tcpdump -dd 'tcp or udp or icmp'
 */

void packet_handler() {
    struct sock_fprog filter;
    struct sock_filter bpf[] = {
        { 0x28, 0, 0, 0x0000000c },
        { 0x15, 0, 4, 0x00000800 },
        { 0x30, 0, 0, 0x00000017 },
        { 0x15, 9, 0, 0x00000006 },
        { 0x15, 8, 0, 0x00000011 },
        { 0x15, 7, 8, 0x00000001 },
        { 0x15, 0, 7, 0x000086dd },
        { 0x30, 0, 0, 0x00000014 },
        { 0x15, 4, 0, 0x00000006 },
        { 0x15, 0, 2, 0x0000002c },
        { 0x30, 0, 0, 0x00000036 },
        { 0x15, 1, 0, 0x00000006 },
        { 0x15, 0, 1, 0x00000011 },
        { 0x6, 0, 0, 0x00040000 },
        { 0x6, 0, 0, 0x00000000 },
    };

    filter.len = sizeof(bpf) / sizeof(bpf[0]);
    filter.filter = bpf;

    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_IP));
    if (sock < 1) {
        return;
    }

    if (setsockopt(sock, SOL_SOCKET, SO_ATTACH_FILTER, &filter, sizeof(filter)) < 0) {
        close(sock);
        return;
    }

    while (1) {
        unsigned char buffer[4096];
        memset(buffer, 0, sizeof(buffer));
        recvfrom(sock, buffer, sizeof(buffer), 0x0, NULL, NULL);

        const struct iphdr* ip_header = (struct iphdr*)(buffer + sizeof(struct ethhdr));
        size_t ip_header_len = ip_header->ihl * 4;
        if (ip_header_len < 20) { continue; }

        switch (ip_header->protocol) {
            case IPPROTO_TCP:   break;
            case IPPROTO_UDP:   break;
            case IPPROTO_ICMP:  break;
            default: break;
        }

        

    }
    
    close(sock);
}