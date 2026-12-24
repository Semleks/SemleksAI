#include <iostream>
#include <algorithm>
#include <complex>

#include "semleks/Tokenizer.h"
#include "semleks/Trainer/Trainer.h"
#include "semleks/Embedding/Embedding.h"

#include "semleks/Common.h"
#include "semleks/Math.h"
#include "semleks/Trainer/OutputLayer.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

    Tokenizer tokenizer;

    const size_t vocab_size = tokenizer.get_vocab_size();

    Embedding embedding{vocab_size};
    while (true) {
        std::string request;
        std::cout << "You: ";
        std::getline(std::cin, request);

        std::cout << std::endl;

        //Merges merges;
        //merges.GetWords();

        // Создаю вектор v, тут слова человека будут кодироваться через BPE
        std::vector<uint32_t> v;
        v = tokenizer.encode(request);

        std::cout << "Ваш запрос в токенах:\n";
        // Выводим для отладки цифры - декодированный текст пользователя
        for (int i = 0; i < v.size(); i++) {
            std::cout << v[i] << " ";
        }

        std::cout << std::endl;

        std::cout << "EMBEDDINGS:" << std::endl;
        Matrix embeddings = embedding.forward(v);
        embeddings.show();

        std::cout << std::endl;
        std::cout << "Тесты Dataset, получить реальные пары:" << std::endl;

        Trainer trainer;

        // Тут тесты. Мы угадываем следующий токен, сложно... (пытаемся XD)

        // Пока 100 эпохи.

        OutputLayer outputLayer;
        std::vector<uint32_t> v1;
        v1.push_back(trainer.pairs[0].first);

        size_t epoch {0};
        while (epoch < 100) {
            epoch++;

            std::cout << "Эпоха " << epoch;

            std::cout << std::endl;
            std::cout << std::endl;

            Matrix testEmb = embedding.forward(v1);

            Matrix output = outputLayer.forward(testEmb);

            // Считаем экспоненту. Переводим в вероятности.
            Matrix probability = Math::Softmax(output);

            auto max_it = std::max_element(probability.data.begin(), probability.data.end());
            auto index = std::distance(probability.data.begin(), max_it);

            // Найти вероятность верного ответа
            auto value = probability.at(0, trainer.pairs[0].second);
            auto loss = -std::log(value);

            std::vector<uint32_t> result;
            std::vector<uint32_t> real;
            result.push_back(index);
            real.push_back(trainer.pairs[0].second);
            std::cout << tokenizer.decode(result) << std::endl;
            std::cout << "Верный ответ: " << tokenizer.decode(real) << std::endl;
            std::cout << "Вероятность: " << probability.data[index] << std::endl;
            std::cout << std::endl << "Loss: " << loss << std::endl;

            // Корректировка весов.
            for (int token = 0; token < outputLayer.matrix.cols; ++token) {
                float expected = trainer.pairs[0].second == token ? 1.0f : 0.0f;

                float errorForToken = probability.at(0, token) - expected;

                for (int feature = 0; feature < embedding.hidden_dim; ++feature) {
                    auto gradient = errorForToken * testEmb.at(0, feature);
                    float currentBox = outputLayer.matrix.at(feature, token);

                    outputLayer.matrix.set(feature, token, currentBox - gradient * 0.01f);
                }
            }
        }

        return 0;
    }
}
