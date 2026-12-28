CC = clang
CFLAGS = -Wall -Wextra -std=c23 -g -O0
LDLIBS = -lm

SOURCES := $(wildcard day*.c)
DAYS := $(SOURCES:.c=)

.PHONY: all clean sanitize

all: $(DAYS)

$(DAYS): %: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(DAYS) $(SAN_DAYS)

# Build with AddressSanitizer + UBSan into <day>-san binaries
SAN_DAYS := $(addsuffix -san,$(DAYS))
sanitize: $(SAN_DAYS)

$(SAN_DAYS): %-san: %.c
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -o $@ $< $(LDLIBS)
