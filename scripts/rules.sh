#!/usr/bin/env bash
# Usage: sudo scripts/rules.sh up|down
# Sends OUTPUT traffic to NFQUEUE 0, except your SSH session.
# --queue-bypass: if maskon is not running, packets pass untouched.
set -euo pipefail
case "${1:-}" in
  up)
    iptables -I OUTPUT 1 -p tcp --sport 22 -j ACCEPT
    iptables -I OUTPUT 2 -j NFQUEUE --queue-num 0 --queue-bypass
    ;;
  down)
    iptables -D OUTPUT -j NFQUEUE --queue-num 0 --queue-bypass || true
    iptables -D OUTPUT -p tcp --sport 22 -j ACCEPT || true
    ;;
  *) echo "usage: $0 up|down"; exit 1 ;;
esac
iptables -L OUTPUT -n --line-numbers
