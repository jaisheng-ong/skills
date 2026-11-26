#!/usr/bin/env bash
# test_echodev.sh - checks /dev/echodev after `sudo insmod echodev.ko`.
# NOTE: not run on the author's machine; your VM run is the real check.
set -u
dev=/dev/echodev
fail=0
ok()  { echo "PASS  $1"; }
bad() { echo "FAIL  $1"; fail=1; }

[ -c "$dev" ] && ok "$dev exists and is a character device" || { bad "$dev missing (is the module loaded?)"; exit 1; }

printf 'hello kernel' > "$dev"
[ "$(cat "$dev")" = "hello kernel" ] && ok "read returns what was written" || bad "read/write mismatch"

printf 'second' > "$dev"
[ "$(cat "$dev")" = "second" ] && ok "a new write replaces the old data" || bad "old data not replaced"

head -c 5000 /dev/zero | tr '\0' 'x' > "$dev" 2>/dev/null
len=$(cat "$dev" | wc -c)
[ "$len" -le 1024 ] && [ "$len" -gt 0 ] && ok "oversized write is truncated to the buffer ($len bytes)" || bad "oversized write handled badly ($len bytes)"

sudo dmesg | tail -n 20 | grep -qiE 'BUG|Oops|general protection' && bad "kernel log shows an Oops/BUG" || ok "no Oops/BUG in recent dmesg"

[ $fail -eq 0 ] && echo "== echodev: all checks passed ==" || echo "== echodev: some checks failed =="
exit $fail
