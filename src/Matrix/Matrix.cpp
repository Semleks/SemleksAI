//
// Created by semleks on 18.06.2026.
//

#include "semleks/Matrix/Matrix.h"

#include <iostream>

float Matrix::at(int r, int c) const {
    return data[r * cols + c];
}

void Matrix::set(int r, int c, float v) {
    size_t index = r * cols + c;
    data[index] = v;
}

void Matrix::show() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << at(i, j) << " ";
        }

        std::cout << std::endl;
    }
}
