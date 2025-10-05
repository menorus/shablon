#pragma once
#include "Pattern.h"

using namespace System::Collections::Generic;

ref class PatternSet {
public:
    int blockSize;
    List<Pattern^>^ patterns;

    PatternSet(int blockSize);

    Pattern^ FindBestMatch(array<int, 2>^ block);
};
