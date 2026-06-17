#include "Merges.h"

#include <fstream>
#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <cstdint>

struct WordState {
    std::vector<uint32_t> tokens;
    size_t count = 0;
};

void Merges::GetWords() {
    // Тут Split на стероидах, оптимизирован под большие данные.

    // Пусть датасет (тексты) будут в dataset.txt

    std::string corpus;

    size_t size = std::filesystem::file_size("/home/semleks/CLionProjects/SemleksAI/Merges/dataset.txt");
    std::ifstream file("/home/semleks/CLionProjects/SemleksAI/Merges/dataset.txt");
    corpus.resize(size);
    file.read(&corpus[0], size);
    file.close();

    std::vector<std::string_view> words = LookForBoardersWords(corpus);

    std::vector<WordState> active_words;

    std::unordered_map<std::string_view, size_t> word_counts;
    for (int i = 0; i < words.size(); i++) {
        word_counts[words[i]]++;
    }

    for (auto word : word_counts) {
        std::vector<uint32_t> tokens;

        for (auto l : word.first) {
            tokens.push_back(l);
        }

        WordState state(tokens, word.second);
        active_words.push_back(state);
    }

    // Выхлоп работы
    std::ofstream merges_file("/home/semleks/CLionProjects/SemleksAI/Merges/merges.txt");
    std::ofstream vocab_file("/home/semleks/CLionProjects/SemleksAI/Merges/vocab.txt");

    std::vector<std::string> vocab(256);

    for (int i = 0; i < 256; i++) {
        vocab[i] = (char)i;
    }

    uint32_t next_token_id = 256;
    while (next_token_id < 32000) {
        std::unordered_map<uint64_t, int> pair_counts;
        for (auto word : active_words) {
            if (word.tokens.size() < 2)
                continue;

            for (int i = 0; i < word.tokens.size() - 1; i++) {
                uint64_t key = (static_cast<uint64_t>(word.tokens[i]) << 32) | word.tokens[i + 1];
                pair_counts[key] += word.count;
            }
        }

        // Победители
        int max_count = 0;
        uint64_t best_pair_key = 0;
        for (const auto& [key, count] : pair_counts) {
            if (count > max_count) {
                max_count = count;
                best_pair_key = key;
            }
        }

        // Unboxing
        uint32_t restored_left = best_pair_key >> 32;
        uint32_t restored_right = best_pair_key & 0xFFFFFFFF;

        // Слияние и сохрание
        for (auto& word : active_words) {
            std::vector<uint32_t> new_tokens;

            int i = 0;
            while (i < word.tokens.size()) {
                if (i + 1 < word.tokens.size() && word.tokens[i] == restored_left && word.tokens[i + 1] == restored_right) {
                    new_tokens.push_back(next_token_id);
                    i += 2;
                    continue;
                }

                new_tokens.push_back(word.tokens[i]);
                i++;
            }

            word.tokens = std::move(new_tokens);
        }

        std::string new_token_str = vocab[restored_left] + vocab[restored_right];
        vocab.push_back(new_token_str);

        merges_file << restored_left << " " << restored_right << "\n";
        next_token_id++;

        if (max_count < 2)
            break;
    }

    for (int i = 0; i < vocab.size(); i++) {
        vocab_file << i << " " << vocab[i] << "\n";
    }

    std::cout << "Обучние прошло. Готово!" << std::endl;
    // for (auto a: active_words) {
    //     std::cout << a.count << " <- count. Tokens: ";
    //     for (int i = 0; i < a.tokens.size(); i++) {
    //         std::cout << a.tokens[i] << "(" << (char)a.tokens[i] << ") ";
    //     }
    //
    //     std::cout << std::endl;
    // }
}

std::vector<std::string_view> Merges::LookForBoardersWords(std::string_view corpus) {
    bool inWord = false;
    size_t start_index = 0;

    std::vector<std::string_view> vector;
    for (size_t i = 0; i < corpus.length(); i++) {
        if ((corpus[i] == ' ' || corpus[i] == ',' || corpus[i] == '.' || corpus[i] == ':' || corpus[i] == ';' || corpus[
                 i] == '?' || corpus[i] == '!') && inWord) {
            // Слово окончилось.

            std::string_view stringView(&corpus[start_index], i - start_index);
            vector.push_back(stringView);
            inWord = false;
        }

        if (!inWord && !(corpus[i] == ' ' || corpus[i] == ',' || corpus[i] == '.' || corpus[i] == ':' || corpus[i] ==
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

Merges::~Merges() {
    std::cout << "The \"Merges\" component has been successfully unloaded." << std::endl;
}

Merges::Merges() {
    std::cout << "The \"Merges\" component has been launched successfully." << std::endl;
}
