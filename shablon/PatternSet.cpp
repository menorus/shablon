#include "PatternSet.h"

PatternSet::PatternSet(int blockSize) {
    this->blockSize = blockSize;
    patterns = gcnew List<Pattern^>();

    // === Простейшие шаблоны (32 штуки) ===
    for (int i = 0; i < 32; i++) {
        Pattern^ p = gcnew Pattern(blockSize);

        for (int y = 0; y < blockSize; y++) {
            for (int x = 0; x < blockSize; x++) {
                int val = 0;

                switch (i) {
                case 0: val = 0; break; // черный
                case 1: val = 255; break; // белый
                case 2: val = (x < blockSize / 2 ? 0 : 255); break; // левая половина черная
                case 3: val = (y < blockSize / 2 ? 0 : 255); break; // верхняя половина черная
                case 4: val = ((x + y) % 2 == 0 ? 0 : 255); break; // шахматка 2x2
                case 5: val = ((x / 2 + y / 2) % 2 == 0 ? 0 : 255); break; // шахматка крупная
                case 6: val = (x * 255 / blockSize); break; // горизонтальный градиент
                case 7: val = (y * 255 / blockSize); break; // вертикальный градиент
                case 8: val = ((x > y) ? 0 : 255); break; // диагональ 
                case 9: val = ((x + y < blockSize) ? 0 : 255); break; // диагональ 
                case 10: val = (x % 2 == 0 ? 0 : 255); break; // вертикальные линии
                case 11: val = (y % 2 == 0 ? 0 : 255); break; // горизонтальные линии
                case 12: val = (x % 3 == 0 ? 0 : 255); break; // вертикальные линии чаще
                case 13: val = (y % 3 == 0 ? 0 : 255); break; // горизонтальные линии чаще
                case 14: val = ((x + y) % 3 == 0 ? 0 : 255); break; // диагональный узор
                case 15: val = (x < y ? 0 : 255); break; // половина по диагонали
                case 16: val = (x > blockSize / 3 && x < 2 * blockSize / 3 ? 0 : 255); break; // вертикальная полоса
                case 17: val = (y > blockSize / 3 && y < 2 * blockSize / 3 ? 0 : 255); break; // горизонтальная полоса
                case 18: val = ((x + y) % 4 < 2 ? 0 : 255); break; // полосы диагональные
                case 19: val = ((x * y) % 2 == 0 ? 0 : 255); break; // шахматка по формуле
                case 20: val = ((x + y) % 5 == 0 ? 0 : 255); break; // редкая сетка
                case 21: val = ((x - y) % 2 == 0 ? 0 : 255); break; // диагональ обратная
                case 22: val = (x < blockSize / 4 ? 0 : 255); break; // левая узкая полоса
                case 23: val = (y < blockSize / 4 ? 0 : 255); break; // верхняя узкая полоса
                case 24: val = (x > 3 * blockSize / 4 ? 0 : 255); break; // правая узкая полоса
                case 25: val = (y > 3 * blockSize / 4 ? 0 : 255); break; // нижняя узкая полоса
                case 26: val = ((x + y) % 2 == 0 ? (x * 255 / blockSize) : 255); break; // смешанный
                case 27: val = (x < blockSize / 2 ? (y * 255 / blockSize) : 255); break; // половина градиент
                case 28: val = ((x * x + y * y) < (blockSize * blockSize / 4) ? 0 : 255); break; // круг
                case 29: val = (((x - blockSize / 2) * (x - blockSize / 2) + (y - blockSize / 2) * (y - blockSize / 2)) < (blockSize * blockSize / 6) ? 0 : 255); break; // центр круг
                case 30: val = (x ^ y) % 2 == 0 ? 0 : 255; break; // XOR-паттерн
                case 31: val = ((x + 2 * y) % 4 == 0 ? 0 : 255); break; // наклонные линии
                }

                p->data[y, x] = val;
            }
        }
        patterns->Add(p);
    }
}

Pattern^ PatternSet::FindBestMatch(array<int, 2>^ block) {
    double best = 1e18;
    Pattern^ bestP = nullptr;
    for each (Pattern ^ p in patterns) {
        double d = p->Compare(block);
        if (d < best) {
            best = d;
            bestP = p;
        }
    }
    return bestP;
}
