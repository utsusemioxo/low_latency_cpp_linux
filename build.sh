#!/bin/bash
set -e
echo "build.sh started"
BUILD_DIR=cmake-build-release

CMAKE=$(which cmake)
NINJA=$(which ninja)

$CMAKE -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_CXX_COMPILER=g++ -DCMAKE_MAKE_PROGRAM=$NINJA -G Ninja -S . -B "$BUILD_DIR"

ln -sf "$BUILD_DIR/compile_commands.json" compile_commands.json

$CMAKE --build "$BUILD_DIR" --target clean -j 4
$CMAKE --build "$BUILD_DIR" --target all -j 4
