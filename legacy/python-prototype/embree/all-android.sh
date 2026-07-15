#!/bin/bash
set -e
if [ ! -d "android" ]; then
  mkdir android
fi

for arch in arm64-v8a x86_64; do
  printf 'Targeting android %s\n\n' "$arch"
  ./install.sh android $arch
  ./build.sh   android $arch
  if [ ! -d "android/$arch" ]; then
    mkdir "android/$arch"
  fi
  mv libray.so "android/$arch"
done

