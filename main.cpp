#include <iostream>
#include <algorithm>

#include "semleks/Tokenizer.h"

#include "../Merges/Merges.h"

#include "semleks/Common.h"
#include "semleks/Math.h"
#include "semleks/Embedding/Embedding.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

    Tokenizer tokenizer;
    while (true) {
        std::string request;
        std::cout << "You: ";
        std::getline(std::cin, request);

        std::cout << std::endl;

        Merges merges;
        merges.GetWords();
        return 0;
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
        std::cout << std::endl;
    }
}