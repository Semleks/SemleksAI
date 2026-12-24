//
// Created by semleks on 18.06.2026.
//

#ifndef SEMLEKSAI_EMBEDDING_H
#define SEMLEKSAI_EMBEDDING_H

#include <cstdint>
#include <vector>

#include "semleks/Matrix/Matrix.h"

class Embedding {
public:
    size_t vocab_size;
    size_t hidden_dim = 16;

    Matrix weights;
    explicit Embedding(size_t v);

    Matrix forward(std::vector<uint32_t> tokens);
};


#endif //SEMLEKSAI_EMBEDDING_H