#include "semleks/Trainer/OutputLayer.h"

#include <random>

#include "semleks/Common.h"
#include "semleks/Math.h"
#include "semleks/Matrix/Matrix.h"

OutputLayer::OutputLayer() : matrix(16, Config::vocab_size) {
    std::random_device rd;
    std::mt19937 gen(rd());

    for (int i = 0; i < matrix.rows; i++) // По строкам
    {
        // По столбцам
        for (int j = 0; j < matrix.cols; j++) {
            std::uniform_real_distribution<float> distrib(-0.1, 0.1);
            float random_number = distrib(gen);
            matrix.set(i, j, random_number);
        }
    }
}

Matrix OutputLayer::forward(Matrix embedding) {
    Matrix output = Math::MatMul(embedding, matrix);

    return output;
}