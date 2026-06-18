//
// Created by semleks on 18.06.2026.
//

#include "../../include/semleks/Embedding/Embedding.h"

#include <random>

Embedding::Embedding() {
    std::random_device rd;
    std::mt19937 gen(rd());

    for (int i = 0; i < vocab_size; i++) // По строкам
    {
        // По столбцам
        for (int j = 0; j < hidden_dim; j++) {
            std::uniform_real_distribution<float> distrib(-0.1, 0.1);
            float random_number = distrib(gen);
            weights.set(i, j, random_number);
        }
    }
}
