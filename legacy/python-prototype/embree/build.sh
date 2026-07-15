#!/bin/bash
set -e
dir="$PWD"

source embree-4.0.1.x86_64.linux/embree-vars.sh
export JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64

if [ -d build ]; then
  rm -rf build
fi
mkdir build && cd build
if [ "$1" == "android" ]; then
  if [ "$2" != "arm64-v8a" ] && [ "$2" != "x86_64" ]; then
    printf "Argument two must be arm64-v8a or x86_64\n"
    exit 1
  fi

  ANDROID_SDK_ROOT=$HOME/Android/Sdk/
  ANDROID_NDK_ROOT=$HOME/Android/Sdk/ndk/25.2.9519653
  CMAKE_BIN=$ANDROID_SDK_ROOT/cmake/3.22.1/bin/cmake
  $CMAKE_BIN \
    -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_ROOT/build/cmake/android.toolchain.cmake" \
    -DANDROID_ABI="$2" \
    -DANDROID_NATIVE_API_LEVEL=21 \
    -Dembree_DIR="$dir/embree-4.0.1.x86_64.linux/lib/cmake/embree-4.0.1/" \
    -DJNI=ON \
    ..
  $CMAKE_BIN --build .
else
  cmake -D embree_DIR="$dir"/embree-4.0.1.x86_64.linux/lib/cmake/embree-4.0.1/ -DJNI=OFF ..
  make
fi

mv libray.so ..
cd ..
rm -r build
