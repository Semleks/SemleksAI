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

    for (auto a: active_words) {
        std::cout << a.count << " <- count. Tokens: ";
        for (int i = 0; i < a.tokens.size(); i++) {
            std::cout << a.tokens[i] << "(" << (char)a.tokens[i] << ") ";
        }

        std::cout << std::endl;
    }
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
