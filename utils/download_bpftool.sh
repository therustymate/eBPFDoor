mkdir -p ./bin

curl -fsSL "https://github.com/libbpf/bpftool/releases/download/v7.8.1/bpftool-v7.8.1-amd64.tar.gz" | tar -xz -C ./bin

chmod +x ./bin/bpftool