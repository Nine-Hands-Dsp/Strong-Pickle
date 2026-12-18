#!/bin/bash
# Strong Pickle - compilation locale macOS (Xcode + CMake). Binaire universel arm64 + x86_64.
cd "$(dirname "$0")"
OPT=""; [ -n "$1" ] && OPT="-DJUCE_DIR=$1"
cmake -B build -G Xcode $OPT && cmake --build build --config Release --parallel && \
echo "Done : build/StrongPickle_artefacts/Release/VST3/Strong Pickle.vst3 -> ~/Library/Audio/Plug-Ins/VST3"
