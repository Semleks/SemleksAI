//
// Created by semleks on 18.06.2026.
//

#include "../../include/semleks/Embedding/Embedding.h"

#include <random>

Embedding::Embedding(size_t v) : vocab_size(v), weights(v, hidden_dim) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> distrib(-0.1, 0.1);

    for (size_t i = 0; i < vocab_size; i++) // По строкам
    {
        // По столбцам
        for (size_t j = 0; j < hidden_dim; j++) {
            float random_number = distrib(gen);
            weights.set(i, j, random_number);
        }
    }
}

Matrix Embedding::forward(std::vector<uint32_t> tokens) {
    size_t seq_len = tokens.size();

    Matrix outputMatrix(seq_len, hidden_dim);

    for (size_t i = 0; i < seq_len; i++) {
        uint32_t token_id = tokens[i];

        if (token_id >= vocab_size) {
            throw std::out_of_range("token_id out of range. Error in Embedding::forward class.");
        }

        const float* src_ptr = weights.get_row_ptr(token_id);
        float* dest_ptr = outputMatrix.get_row_ptr(i);

        std::copy(src_ptr, src_ptr + hidden_dim, dest_ptr);
    }

    return outputMatrix;
}
