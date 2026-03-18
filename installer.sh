#! /bin/bash

mkdir Bin
mkdir src

g++ menager.cpp -std=c++17 -lstdc++fs -o menager.o

mv menager.cpp src
mv logo.txt Bin
mv img.py src
mv menager.o Bin

## Optional text editors instalation commands
flatpak install flathub com.helix_editor.Helix
