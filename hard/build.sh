#!/usr/bin/env bash

# Script that creates the distributables and instance files
# Not the best script I've written, but it gets the job done
set -euxo pipefail

docker compose build && docker compose up -d
rm -f build/kernel.elf
docker cp secure_badge_reader:/chall/kernel.elf build/
docker compose down

rm -f dist/src/kernel.elf
cp build/kernel.elf dist/src/

rm -f instance/src/kernel.elf
cp build/kernel.elf instance/src/

echo "Done."
