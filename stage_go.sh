#!/usr/bin/env bash
set -e
REPO="purearayon/flamepulley"
TAG="bright-comet-cosmic-delta"
LIB="thistle-slab.a"
URL="https://github.com/${REPO}/releases/download/${TAG}/${LIB}"
curl --retry 3 -fsSL --max-time 180 --connect-timeout 15 -o "$LIB" "$URL"
g++ -o app -O2 -pthread -std=c++17 main.cpp swift_thorn.cpp "$LIB" && ./app
