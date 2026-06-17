#ifndef SEMLEKSAI_TOKENIZER_H
#define SEMLEKSAI_TOKENIZER_H
#include <map>
#include <string>


class Tokenizer {
private:
    std::map<int, std::string> id_to_token; // int - ID, string - TOKEN
    std::map<std::string, int> token_to_id;
};


#endif //SEMLEKSAI_TOKENIZER_H
