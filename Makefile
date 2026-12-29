CC = cc
CFLAGS = -Wall -Wextra -Wpedantic -O2
LDLIBS = -lX11 -lm

TARGET = dashmodeclock
SOURCE = dashmodeclock.c

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),FreeBSD)
    CFLAGS += -I/usr/local/include
    LDFLAGS += -L/usr/local/lib
endif

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
