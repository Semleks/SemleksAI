#ifndef SEMLEKSAI_MERGES_H
#define SEMLEKSAI_MERGES_H
#include <string_view>
#include <vector>


class Merges {
public:
    void GetWords();

    std::vector<std::string_view> LookForBoardersWords(std::string_view corpus);

    Merges();
    ~Merges();
};


#endif //SEMLEKSAI_MERGES_H
