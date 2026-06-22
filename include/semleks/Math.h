//
// Created by semleks on 18.06.2026.
//

#ifndef SEMLEKSAI_MATH_H
#define SEMLEKSAI_MATH_H

#include <semleks/Matrix/Matrix.h>

class Math {
public:
    static Matrix MatMul(const Matrix& a, const Matrix& b);

    static Matrix Softmax(Matrix logits);
};


#endif //SEMLEKSAI_MATH_H