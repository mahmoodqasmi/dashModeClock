CC = cc
CFLAGS = -Wall -Wextra -Wpedantic -O2
LDLIBS = -lX11 -lm

TARGET = dashmodeclock
SOURCE = dashmodeclock.c

$(TARGET): $(SOURCE)
	@case `uname -s` in \
		FreeBSD) \
			EXTRA_CFLAGS="-I/usr/local/include"; \
			EXTRA_LDFLAGS="-L/usr/local/lib"; \
			;; \
	esac; \
	$(CC) $(CFLAGS) $$EXTRA_CFLAGS $(LDFLAGS) $$EXTRA_LDFLAGS -o $@ $(SOURCE) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
