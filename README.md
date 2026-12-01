# eBPFDoor
Enhanced BPFDoor for Adversary Emulation and Detection Engineering

## Disclaimer
> [!WARNING]
> This project and all associated materials are provided **strictly for authorized red teaming and educational purposes only**.
> 
> **Unauthorized engagements using this project and associated materials are strictly prohibited**. Unauthorized access on devices using this project and associated materials may cause serious legal consequences.

## Configuration
```c
#define PID_PATH "/tmp/.door.pid"
#define MANUAL_CUSTOM_TIME 1225394236
#define MANUAL_CUSTOM_PROCESS_NAME "/usr/lib/systemd/systemd"
```

### Configuration Options

| Configuration                | Description                                             |
|:-----------------------------|:--------------------------------------------------------|
| `PID_PATH`                   | Path to the PID file used to prevent multiple instances. |
| `MANUAL_CUSTOM_TIME`         | Custom timestamp for file timestomping.                  |
| `MANUAL_CUSTOM_PROCESS_NAME` | Custom process name for process masquerading.           |

## Build
```bash
# Compile Commands
make            # Default
make clean      # Cleanup
make strip      # Symbol Removal
make rebuild    # Build After Cleanup
```


## References
* [https://github.com/gwillgues/BPFDoor](https://github.com/gwillgues/BPFDoor)
* [https://github.com/libbpf/bpftool](https://github.com/libbpf/bpftool)
* [https://www.infradead.org/~mchehab/kernel_docs/networking/filter.html](https://www.infradead.org/~mchehab/kernel_docs/networking/filter.html)