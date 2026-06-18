//
// Created by semleks on 18.06.2026.
//

#include "../include/semleks/Math.h"

#include <iostream>
#include <ostream>
#include <semleks/Matrix/Matrix.h>

// Перемножение матриц
Matrix Math::MatMul(const Matrix& a, const Matrix& b) {
    if (a.get_cols() != b.get_rows()) {
        std::cerr << "Error Math.h 11 line.." << std::endl;
        throw std::logic_error("Math.h 11 line..");
    }

    int M = a.get_rows();
    int N = b.get_cols();
    int K = a.get_cols();

    Matrix c(M, N);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            float sum = 0.0f;

            for (int k = 0; k < K; k++) {
                float val_a = a.at(i, k);
                float val_b = b.at(k, j);
                sum += val_a * val_b;
            }

            c.set(i, j, sum);
        }
    }

    return c;
}
