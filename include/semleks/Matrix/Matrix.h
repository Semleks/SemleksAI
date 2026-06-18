//
// Created by semleks on 18.06.2026.
//

#ifndef SEMLEKSAI_MATRIX_H
#define SEMLEKSAI_MATRIX_H
#include <vector>


class Matrix {
public:
    std::vector<float> data;
    size_t rows = 0;
    size_t cols = 0;

    float at(int r, int c) const;
    void set(int r, int c, float val);

    Matrix(const size_t r, const size_t c) : rows(r), cols(c), data(r * c, 0.0f) {

    };

    void show();

    size_t get_rows() const { return rows; }
    size_t get_cols() const { return cols; }

    float* get_row_ptr(size_t r) {
        return &data[r * cols];
    }

    const float* get_row_ptr(size_t r) const {
        return &data[r * cols];
    }
};


#endif //SEMLEKSAI_MATRIX_H