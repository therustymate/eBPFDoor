#!/usr/bin/env bash

RULE_DIR="./yara"
SCAN_DIR="./bin"

if ! command -v yara &>/dev/null; then
    echo "[-] YARA is not installed."
    exit 1
fi

if [[ ! -d "$RULE_DIR" || ! -d "$SCAN_DIR" ]]; then
    echo "[-] Rule or scan directory does not exist."
    exit 1
fi

shopt -s nullglob

for rule in "$RULE_DIR"/*.yar; do
    echo "[*] Scanning with $(basename "$rule")"

    yara -r -s "$rule" "$SCAN_DIR"

    echo
done

echo "[+] Scan completed."