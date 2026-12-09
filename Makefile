.PHONY: all clean

V ?= 0

ifeq ($(OS),Windows_NT)
    SHELL := C:/msys64/usr/bin/bash.exe
    .SHELLFLAGS := -c
else
    SHELL := /bin/sh
endif

all:
	@export PATH="/ucrt64/bin:/usr/bin:/bin:$$PATH"; \
	if [ "$(V)" = "1" ]; then \
		cmake -S . -B build && \
		cmake --build build --parallel --verbose; \
	else \
		./build.sh; \
	fi

clean:
	@export PATH="/ucrt64/bin:/usr/bin:/bin:$$PATH"; \
	rm -rf build