#ifndef SEMLEKSAI_OUTPUTLAYER_H
#define SEMLEKSAI_OUTPUTLAYER_H

#include "semleks/Matrix/Matrix.h"

class OutputLayer {
public:
    Matrix matrix;

    OutputLayer();

    Matrix forward(Matrix embedding);
};


#endif //SEMLEKSAI_OUTPUTLAYER_H
