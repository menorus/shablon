#include "Compressor.h"

Compressor::Compressor(int blockSize) {
    this->blockSize = blockSize;
    pset = gcnew PatternSet(blockSize);
}

// »звлекаем блок из Bitmap в матрицу
array<int, 2>^ Compressor::GetBlock(Bitmap^ bmp, int startX, int startY) {
    array<int, 2>^ block = gcnew array<int, 2>(blockSize, blockSize);

    for (int y = 0; y < blockSize; y++) {
        for (int x = 0; x < blockSize; x++) {
            int px = startX + x;
            int py = startY + y;
            if (px >= bmp->Width || py >= bmp->Height) {
                block[y, x] = 255; // белым заполним кра€
                continue;
            }
            Color c = bmp->GetPixel(px, py);
            int gray = (c.R + c.G + c.B) / 3; // градации серого
            block[y, x] = gray;
        }
    }
    return block;
}

// –исуем шаблон в Bitmap
void Compressor::DrawBlock(Bitmap^ bmp, int startX, int startY, Pattern^ p) {
    for (int y = 0; y < blockSize; y++) {
        for (int x = 0; x < blockSize; x++) {
            int px = startX + x;
            int py = startY + y;
            if (px >= bmp->Width || py >= bmp->Height) continue;

            int v = p->data[y, x];
            Color c = Color::FromArgb(v, v, v);
            bmp->SetPixel(px, py, c);
        }
    }
}

// —жатие Bitmap
Bitmap^ Compressor::Compress(Bitmap^ input) {
    Bitmap^ result = gcnew Bitmap(input->Width, input->Height);

    for (int y = 0; y < input->Height; y += blockSize) {
        for (int x = 0; x < input->Width; x += blockSize) {
            array<int, 2>^ block = GetBlock(input, x, y);
            Pattern^ best = pset->FindBestMatch(block);
            DrawBlock(result, x, y, best);
        }
    }

    return result;
}
