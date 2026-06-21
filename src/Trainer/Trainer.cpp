#include "semleks/Trainer/Trainer.h"
#include <semleks/Tokenizer.h>

#include <filesystem>
#include <fstream>
#include <string>

#include "semleks/Common.h"
#include "semleks/Embedding/Embedding.h"

Trainer::Trainer() {
    // Читаем исходный текст, сохраняем.
    size_t size = std::filesystem::file_size("/home/semleks/CLionProjects/SemleksAI/src/Trainer/Dataset/Dataset.txt");
    std::ifstream file("/home/semleks/CLionProjects/SemleksAI/src/Trainer/Dataset/Dataset.txt");
    text.resize(size);
    file.read(&text[0], size);
    file.close();

    for (char &c : text) {
        if (c == ' ')
            c = Config::SpaceSymbol;
    }

    // Генерируем пары:
    // Текущий токен - Следующий правильный токен
    Tokenizer tokenizer;
    std::vector<uint32_t> tokens = tokenizer.encode(text);

    // Тут в tokens у нас просто циферки - токены слов
    for (size_t i = 0; i < tokens.size(); i++) {
        if (i + 1 >= tokens.size())
            continue;

        pairs.push_back({tokens[i], tokens[i + 1]});
    }
}