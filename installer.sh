#! /bin/bash

mkdir Bin
mkdir src

g++ menager.cpp -std=c++17 -lstdc++fs -o menager.o

mv menager.cpp src
mv logo.txt src
mv img.py src
mv menager.o Bin
