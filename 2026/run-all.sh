#!/usr/bin/env bash

BIN="bin"

start=$(date +%s%N)

for day in day*; do
    [[ -d "$day" ]] || continue

    echo "============ ${day} ============"

    "./$BIN/$day" "$day/input.txt"
done

end=$(date +%s%N)

elapsed=$(( (end - start) / 1000000 ))

echo "============ TOTAL ============"
echo "Total execution time: ${elapsed} ms"
