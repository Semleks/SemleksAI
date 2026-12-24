#ifndef SEMLEKSAI_TOKENIZER_H
#define SEMLEKSAI_TOKENIZER_H
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>


class Tokenizer {
private:
    std::vector<std::string> id_to_token; // int - ID, string - TOKEN
    std::unordered_map<std::string, uint32_t> token_to_id;
    std::unordered_map<uint64_t, int> merge_ranks;

    std::vector<std::string_view> LookForBoardersWords(std::string_view corpus);
public:
    std::vector<uint32_t> encode(std::string_view text);
    std::string decode(std::vector<uint32_t> vec);

    size_t get_vocab_size() const {
        return token_to_id.size();
    }

    Tokenizer();
    ~Tokenizer();
};


#endif //SEMLEKSAI_TOKENIZER_H
