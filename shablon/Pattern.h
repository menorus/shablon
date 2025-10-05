#pragma once
using namespace System;

ref class Pattern {
public:
    int size;                  // размер блока (например 4x4)
    array<int, 2>^ data;       // сам шаблон (0..255)

    Pattern(int sz) {
        size = sz;
        data = gcnew array<int, 2>(sz, sz);
    }

    // сравнение блока и шаблона (чем меньше значение, тем ближе)
    double Compare(array<int, 2>^ block) {
        double diff = 0;
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                double d = (double)block[y, x] - data[y, x];
                diff += d * d;
            }
        }
        return diff;
    }
};
