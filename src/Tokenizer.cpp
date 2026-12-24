#include "../include/semleks/Tokenizer.h"

#include <fstream>
#include <iostream>
#include <ranges>

#include <semleks/Common.h>

std::string Tokenizer::decode(std::vector<uint32_t> vec) {
    // Пока-что строка: TOKEN|TOKEN|TOKEN|
    std::string result;

    for (int i = 0; i < vec.size(); i++) {
        if (vec[i] < 256) {
            result += static_cast<char>(vec[i]);
            result += "|";
        } else
            result += id_to_token[vec[i]] + "|";
    }

    return result;
}

std::vector<uint32_t> Tokenizer::encode(std::string_view text) {
    std::vector<uint32_t> final_tokens;

    std::string modified_text(text);
    for (char &c: modified_text) {
        if (c == ' ') {
            c = Config::SpaceSymbol;
        }
    }

    std::vector<std::string_view> words = LookForBoardersWords(modified_text);

    for (std::string_view word: words) {
        if (word.empty()) {
            continue;
        }

        std::vector<uint32_t> current_tokens;
        current_tokens.reserve(word.size());
        for (char c: word) {
            current_tokens.push_back(static_cast<uint8_t>(c));
        }

        while (true) {
            if (current_tokens.size() < 2)
                break;

            int best_rank = 1e9;
            uint32_t best_left = 0;
            uint32_t best_right = 0;
            bool pair_found = false;

            for (size_t l = 0; l < current_tokens.size() - 1; ++l) {
                uint32_t left = current_tokens[l];
                uint32_t right = current_tokens[l + 1];

                uint64_t key = (static_cast<uint64_t>(left) << 32) | right;
                auto it = merge_ranks.find(key);
                if (it != merge_ranks.end()) {
                    int rank = it->second;
                    if (rank < best_rank) {
                        best_rank = rank;
                        best_left = left;
                        best_right = right;
                        pair_found = true;
                    }
                }
            }

            if (!pair_found) {
                break;
            }

            uint32_t merged_id = 256 + best_rank;

            std::vector<uint32_t> merged_tokens;
            merged_tokens.reserve(current_tokens.size());
            size_t j = 0;
            while (j < current_tokens.size()) {
                if (j + 1 < current_tokens.size() && current_tokens[j] == best_left && current_tokens[j + 1] ==
                    best_right) {
                    merged_tokens.push_back(merged_id);
                    j += 2;
                } else {
                    merged_tokens.push_back(current_tokens[j]);
                    j += 1;
                }
            }
            current_tokens = std::move(merged_tokens);
        }

        final_tokens.insert(final_tokens.end(), current_tokens.begin(), current_tokens.end());
    }

    return final_tokens;
}

Tokenizer::Tokenizer() {
    std::ifstream file("/home/semleks/CLionProjects/SemleksAI/Merges/vocab.txt");

    if (file.is_open()) {
        std::string line;

        for (int i = 0; i < 256; i++) {
            id_to_token.push_back(std::to_string((char) i));
            token_to_id[std::to_string(char(i))] = id_to_token.size() - 1;
        }

        while (std::getline(file, line)) {
            auto words = line | std::views::split(' ') | std::views::drop(1);
            auto target_word = *words.begin();

            auto str = std::ranges::to<std::string>(target_word);
            std::string unescaped;
            unescaped.reserve(str.size());
            for (size_t k = 0; k < str.size(); ++k) {
                if (str[k] == '\\' && k + 1 < str.size()) {
                    if (str[k+1] == 'n') {
                        unescaped += '\n'; ++k;
                    }
                    else if (str[k+1] == 'r') {
                        unescaped += '\r'; ++k;
                    }
                    else if (str[k+1] == 't') {
                        unescaped += '\t'; ++k;
                    }
                    else if (str[k+1] == '\\') {
                        unescaped += '\\'; ++k;
                    }
                    else {
                        unescaped += str[k];
                    }
                } else {
                    unescaped += str[k];
                }
            }

            id_to_token.push_back(unescaped);
            token_to_id[unescaped] = id_to_token.size() - 1;
        }

        file.close();
    } else {
        std::cerr << "ERROR: не нашел vocab.txt" << std::endl;
    }

    std::ifstream merges_file("/home/semleks/CLionProjects/SemleksAI/Merges/merges.txt");

    if (merges_file.is_open()) {
        int rank = 0;

        int left, right;
        while (merges_file >> left >> right) {
            auto s = (static_cast<uint64_t>(left) << 32) | right;
            merge_ranks[s] = rank;
            rank++;
        }
    } else {
        std::cerr << "ERROR: не нашел merges.txt" << std::endl;
    }
}

std::vector<std::string_view> Tokenizer::LookForBoardersWords(std::string_view corpus) {
    bool inWord = false;
    size_t start_index = 0;

    std::vector<std::string_view> vector;
    for (size_t i = 0; i < corpus.length(); i++) {
        if ((corpus[i] == ',' || corpus[i] == '.' || corpus[i] == ':' || corpus[i] == ';' || corpus[
                 i] == '?' || corpus[i] == '!') && inWord) {
            // Слово окончилось.

            std::string_view stringView(&corpus[start_index], i - start_index + 1);

            vector.push_back(stringView);
            inWord = false;
        }

        if (corpus[i] == Config::SpaceSymbol) {
            if (inWord) {
                std::string_view stringView(&corpus[start_index], i - start_index);
                vector.push_back(stringView);
            }

            start_index = i;
            inWord = true;
            continue;
        }

        if (!inWord && !(corpus[i] == Config::SpaceSymbol || corpus[i] == ',' || corpus[i] == '.' || corpus[i] == ':' || corpus[i] ==
                         ';' || corpus[i] == '?' || corpus[i] == '!')) {
            inWord = true;
            start_index = i;
        }
    }

    if (inWord) {
        std::string_view stringView(&corpus[start_index], corpus.length() - start_index);
        vector.push_back(stringView);
    }

    return vector;
}

Tokenizer::~Tokenizer() {
    // Ignored by me YET...
}
