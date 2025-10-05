#pragma once
#include "PatternSet.h"

using namespace System::Drawing;

ref class Compressor {
private:
    int blockSize;
    PatternSet^ pset;

public:
    Compressor(int blockSize);

    Bitmap^ Compress(Bitmap^ input);

private:
    array<int, 2>^ GetBlock(Bitmap^ bmp, int startX, int startY);
    void DrawBlock(Bitmap^ bmp, int startX, int startY, Pattern^ p);
};
