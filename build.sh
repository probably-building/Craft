#!/usr/bin/env bash

GREEN='\033[0;32m'
RED='\033[0;31m'
RESET='\033[0m'

set -o pipefail

# Platform
case "$OSTYPE" in
    msys*|cygwin*)
        CMAKE_GENERATOR=(-G "MinGW Makefiles")
        ;;
    *)
        CMAKE_GENERATOR=()
        ;;
esac

# Configure
log=$(mktemp)
cmake "${CMAKE_GENERATOR[@]}" -S . -B build --log-level=WARNING >"$log" 2>&1 &
pid=$!

dots=1

while kill -0 "$pid" 2>/dev/null; do
    case "$dots" in
    1) message=" Configuring." ;;
    2) message=" Configuring.." ;;
    3) message=" Configuring..." ;;
    esac

    printf "\r\033[K%s" "$message"
    sleep 0.5
    dots=$((dots % 3 + 1))
done

wait "$pid"
status=$?

if [ "$status" -eq 0 ]; then
    printf "\r\033[K${GREEN} Configuring: 100%%${RESET}\n"
else
    printf "\r\033[K${RED} Configuration failed.${RESET}\n"
fi

if [ "$status" -ne 0 ]; then
    grep -vE '^-- (Configuring done|Generating done|Build files have been written to:)' "$log"
    rm -f "$log"
    exit "$status"
fi

rm -f "$log"

# Build
cmake --build build --parallel -- -s 2>&1 |
    awk '
/^[[:space:]]*\[[[:space:]]*[0-9]+%\]/ {
    progress = $0
    sub(/^[[:space:]]*\[[[:space:]]*/, "", progress)
    sub(/%.*/, "", progress)

    if (progress == 100) {
        next
    }

    printf "\r\033[K\033[0;37m Building:    %s%%\033[0m", progress
    fflush()
    next
}

{
    printf "\r\033[K%s\n", $0
    fflush()
}
'

status=$?

if [ "$status" -ne 0 ]; then
    printf "\033[0;31m Build failed.\033[0m\n"
    exit "$status"
fi

printf "\r\033[K\033[0;32m Building:    100%%\033[0m\n"
printf "\033[0;32m\n─────Finished─────\033[0m\n"
