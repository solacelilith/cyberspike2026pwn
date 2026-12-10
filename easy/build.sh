#!/usr/bin/env bash

# Script that creates the distributables and instance files
# Not the best script I've written, but it gets the job done
set -euxo pipefail

docker compose build && docker compose up -d
rm -f build/challenge build/libc.so.6 build/ld-linux-x86-64.so.2
docker cp nuclear_encyclopedia:/chall/challenge build/ && chmod +w build/challenge 
docker cp nuclear_encyclopedia:/lib/x86_64-linux-gnu/libc.so.6 build/
docker cp nuclear_encyclopedia:/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2 build/
docker compose down

rm -f dist/src/challenge dist/src/libc.so.6 dist/src/ld-linux-x86-64.so.2
cp build/challenge build/libc.so.6 build/ld-linux-x86-64.so.2 dist/src/

rm -f instance/src/challenge
cp build/challenge instance/src/

echo "Done."
