#!/bin/bash

writefile="$1"
writestr="$2"

if [ $# -ne 2 ]; then
    echo "Error: Two arguments are required."
    echo "Usage: $0 <writefile> <writestr>"
    exit 1
fi

writedir=$(dirname "$writefile")

mkdir -p "$writedir"

if ! printf '%s\n' "$writestr" > "$writefile"; then
    echo "Error: Could not create file '$writefile'."
    exit 1
fi
