//
// Created by semleks on 18.06.2026.
//

#include "../include/semleks/Math.h"

#include <complex>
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

// Считаем вероятности :)
Matrix Math::Softmax(Matrix logits) {
    Matrix output(logits.rows, logits.cols);

    // Проходимся по строчкам и считаем вероятность по экспоненте.
    // Изначально находим максимум и тупо вычитаем из всех, чтобы исключить переполнение =-=
    for (int i = 0; i < logits.rows; i++) // По строкам
    {
        float* row_begin = logits.get_row_ptr(i);
        float* row_end = row_begin + logits.get_cols();
        auto max_it = std::max_element(row_begin, row_end);

        float sum = 0.0f;
        for (int j = 0; j < logits.cols; j++) {
            float currentValue = logits.at(i, j) - *max_it;
            float expValue = std::exp(currentValue);

            output.set(i, j, expValue);
            sum += expValue;
        }

        for (int j = 0; j < logits.cols; j++) {
            float finalValue = output.at(i, j) / sum;
            output.set(i, j, finalValue);
        }
    }

    return output;
}