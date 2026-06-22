#include <iostream>
#include <algorithm>

#include "semleks/Tokenizer.h"
#include "semleks/Trainer/Trainer.h"
#include "semleks/Embedding/Embedding.h"

#include "semleks/Common.h"
#include "semleks/Math.h"
#include "semleks/Trainer/OutputLayer.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

    Embedding embedding;
    Tokenizer tokenizer;
    while (true) {
        std::string request;
        std::cout << "You: ";
        std::getline(std::cin, request);

        std::cout << std::endl;

        //Merges merges;
        //merges.GetWords();

        std::vector<uint32_t> v;
        v = tokenizer.encode(request);

        // Matrix a(2, 3);
        // for (int i = 0; i < a.rows; i++) // По строкам
        // {
        //     // По столбцам
        //     for (int j = 0; j < a.cols; j++) {
        //         a.set(i, j, 1);
        //     }
        // }
        // Matrix b(3, 2);
        // for (int i = 0; i < b.rows; i++) // По строкам
        // {
        //     // По столбцам
        //     for (int j = 0; j < b.cols; j++) {
        //         b.set(i, j, 2);
        //     }
        // }
        //
        // Matrix C = Math::MatMul(a, b);
        // C.show();
        // return 0;

        for (int i = 0; i < v.size(); i++) {
            std::cout << v[i] << " ";
        }
        std::cout << std::endl;

        std::string decodedResult = tokenizer.decode(v);
        std::cout << "DEBUG: " << decodedResult << std::endl;

        std::replace(decodedResult.begin(), decodedResult.end(), Config::SpaceSymbol, ' ');
        decodedResult.erase(std::remove(decodedResult.begin(), decodedResult.end(), '|'), decodedResult.end());

        std::cout << "For User: " << decodedResult << std::endl;
        std::cout << std::endl << std::endl;

        std::cout << "EMBEDDINGS:" << std::endl;
        Matrix embeddings = embedding.forward(v);
        embeddings.show();

        std::cout << std::endl;
        std::cout << "Тесты Dataset, получить реальные пары:" << std::endl;

        Trainer trainer;
        for (auto a : trainer.pairs) {
            std::cout << "Token " << a.first << ". Next: " << a.second << std::endl;
        }

        // Тут тесты. Мы угадываем следующий токен, сложно... (пытаемся XD)
        std::cout << std::endl;
        std::cout << std::endl;
        OutputLayer outputLayer;
        std::vector<uint32_t> v1;
        v1.push_back(trainer.pairs[0].first);
        Matrix testEmb = embedding.forward(v1);

        Matrix output = outputLayer.forward(testEmb);

        // Считаем экспоненту. Переводим в вероятности.
        Matrix probability = Math::Softmax(output);

        auto max_it = std::max_element(probability.data.begin(), probability.data.end());
        auto index = std::distance(probability.data.begin(), max_it);

        std::vector<uint32_t> result;
        std::vector<uint32_t> real;
        result.push_back(index);
        real.push_back(trainer.pairs[0].second);
        std::cout << tokenizer.decode(result) << std::endl;
        std::cout << "Верный ответ: " << tokenizer.decode(real) << std::endl;
        std::cout << "Вероятность: " << probability.data[index]  << std::endl;

    }
}
