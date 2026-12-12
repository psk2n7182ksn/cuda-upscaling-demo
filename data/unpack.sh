#!/usr/bin/env bash

# Source of textures.zip is https://sipi.usc.edu/database/textures.zip
unzip textures.zip
mv textures/*.tiff  input/
rmdir textures/

# Source of sequences.zip is https://sipi.usc.edu/database/sequences.zip
unzip sequences.zip
mv sequences/*.tiff input/
rmdir sequences/
