#!/usr/bin/env bash
# Usage: sudo scripts/rules.sh up|down
# Sends traffic going to the attacker to NFQUEUE 0, except your SSH session.
# --queue-bypass: if maskon is not running, packets pass untouched.

set -euo pipefail
case "${1:-}" in
  up)
    iptables -C OUTPUT -p tcp --sport 22 -j ACCEPT 2>/dev/null || \
      iptables -I OUTPUT 1 -p tcp --sport 22 -j ACCEPT
    iptables -C OUTPUT -d 192.168.1.166 -j NFQUEUE --queue-num 0 --queue-bypass 2>/dev/null || \
      iptables -I OUTPUT 2 -d 192.168.1.166 -j NFQUEUE --queue-num 0 --queue-bypass
    ;;
  down)
    iptables -D OUTPUT -d 192.168.1.166 -j NFQUEUE --queue-num 0 --queue-bypass || true
    iptables -D OUTPUT -p tcp --sport 22 -j ACCEPT || true
    ;;
  *) echo "usage: $0 up|down"; exit 1 ;;
esac
iptables -L OUTPUT -n --line-numbers




