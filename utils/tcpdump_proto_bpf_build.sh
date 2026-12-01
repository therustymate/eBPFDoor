tcpdump -dd 'tcp' > ./bpf/tcp.bpf
tcpdump -dd 'udp' > ./bpf/udp.bpf
tcpdump -dd 'icmp' > ./bpf/icmp.bpf
tcpdump -dd 'tcp or udp or icmp' > ./bpf/all.bpf