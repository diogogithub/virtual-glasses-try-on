#!/bin/bash
set -e
if [ ! -d embree ]; then
  git clone --depth 1 https://github.com/embree/embree
fi
dir="$PWD"
cd embree
cdir="$PWD"

if [ -d build ]; then
  rm -r build
fi
mkdir build && cd build


if [ "$1" == "android" ]; then
  printf "Building for android\n\n"
  if [ "$2" != "arm64-v8a" ] && [ "$2" != "x86_64" ]; then
    printf "Argument two must be arm64-v8a or x86_64\n"
    exit 1
  fi


  ANDROID_SDK_ROOT=$HOME/Android/Sdk/
  ANDROID_NDK_ROOT=$HOME/Android/Sdk/ndk/25.2.9519653
  CMAKE_BIN=$ANDROID_SDK_ROOT/cmake/3.22.1/bin/cmake

  android_opt="-DEMBREE_TASKING_SYSTEM=INTERNAL \
    -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_ROOT/build/cmake/android.toolchain.cmake \
    -DANDROID_ABI=$2 \
    -DANDROID_NATIVE_API_LEVEL=21 \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo"
  # ABI pode ser arm64-v8a ou x86_64
else
  printf "Building for Desktop\n\n"
  CMAKE_BIN=cmake
fi

$CMAKE_BIN "$android_opt" \
  -DEMBREE_TUTORIALS=OFF \
  -DEMBREE_STATIC_LIB=ON \
  -DEMBREE_FILTER_FUNCTION=OFF \
  -DEMBREE_GEOMETRY_QUAD=OFF \
  -DEMBREE_GEOMETRY_CURVE=OFF \
  -DEMBREE_GEOMETRY_SUBDIVISION=OFF \
  -DEMBREE_GEOMETRY_INSTANCE=OFF \
  -DEMBREE_GEOMETRY_USER=OFF \
  -DEMBREE_GEOMETRY_POINT=OFF \
  -DTBB_BUILD_TESTS=OFF \
  "$cdir"

CMAKE_BUILD_PARALLEL_LEVEL=8 $CMAKE_BIN --build .
$CMAKE_BIN --build . -- package
mv embree-4.0.1.x86_64.linux.tar.gz "$dir"
cd "$dir"
if [ -d embree-4.0.1.x86_64.linux ]; then
  rm -rf embree-4.0.1.x86_64.linux
fi
tar xzf embree-4.0.1.x86_64.linux.tar.gz
