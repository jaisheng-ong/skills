# Makefile for the EECE 4029 practice exercises (user space, 01-09).
# The kernel module in 10_kmod/ has its own Makefile.
#
#   make            build all exercises
#   make test       build and run every test (continues past failures, prints a summary)
#   make asan       AddressSanitizer + UBSan builds  (*.asan)  - memory bugs, leaks
#   make tsan       ThreadSanitizer builds           (*.tsan)  - data races (04, 07, 09)
#   make clean
#
# NOTE: written without make/gcc on the author's machine; first run in your Linux VM is the real check.
# Recipe lines below MUST start with a TAB character, not spaces.

CC      ?= gcc
CFLAGS  ?= -std=c11 -D_GNU_SOURCE -Wall -Wextra -g -O0
LDLIBS  := -pthread

PROGS := 01_pointers 02_mini_shell 03_pipes 04_semaphore 05_bankers \
         06_paging 07_block_char_dma 08_fs_inodes 09_sockets

all: $(PROGS)

%: %.c check.h
	$(CC) $(CFLAGS) -pthread $< -o $@ $(LDLIBS)

%.asan: %.c check.h
	$(CC) $(CFLAGS) -pthread -fsanitize=address,undefined -fno-omit-frame-pointer $< -o $@ $(LDLIBS)

%.tsan: %.c check.h
	$(CC) $(CFLAGS) -pthread -fsanitize=thread $< -o $@ $(LDLIBS)

asan: $(addsuffix .asan,$(PROGS))
tsan: 04_semaphore.tsan 07_block_char_dma.tsan 09_sockets.tsan

# Each test gets 60 s; a timeout usually means a deadlock in your code.
test: $(PROGS)
	@pass=0; fail=0; \
	for p in $(PROGS); do \
	  if [ "$$p" = "02_mini_shell" ]; then args="--test"; else args=""; fi; \
	  if timeout 60 ./$$p $$args; then pass=$$((pass+1)); else echo "!! $$p failed or timed out"; fail=$$((fail+1)); fi; \
	done; \
	echo "=== programs fully passing: $$pass / $$((pass+fail)) ==="

clean:
	rm -f $(PROGS) *.asan *.tsan disk.img src.bin dst_chars.bin dst_blocks.bin
	rm -rf fs_test_dir

.PHONY: all test asan tsan clean
