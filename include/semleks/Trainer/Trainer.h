#ifndef SEMLEKSAI_TRAINER_H
#define SEMLEKSAI_TRAINER_H
#include <string>
#include <vector>


class Trainer {
private:
    std::string text;
public:
    Trainer();

    std::vector<std::pair<int, int>> pairs;
};


#endif //SEMLEKSAI_TRAINER_H
