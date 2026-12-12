#!/usr/bin/env bash

nvcc -Ilib/Common -Ilib/Common/UtilNPP --std=c++17 -lnppisu_static -lnppif_static -lnppc_static -lnppig_static -lculibos -lfreeimage src/upscaling.cpp -o bin/upscaling.exe
