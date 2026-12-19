#!/bin/bash

shopt -s globstar nullglob

ROOT=$(dirname $0)/..

cd $ROOT
clang-format-23 --dry-run --Werror include/**/*.{h,hpp} mod/**/*.{h,hpp} decomp/**/*.{h,hpp}
