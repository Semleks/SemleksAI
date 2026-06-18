#include <iostream>
#include <algorithm>

#include "semleks/Tokenizer.h"

#include "../Merges/Merges.h"

#include "semleks/Common.h"
#include "semleks/Embedding/Embedding.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

    Tokenizer tokenizer;
    while (true) {
        std::string request;
        std::cout << "You: ";
        std::getline(std::cin, request);

        std::cout << std::endl;

        Embedding embedding;
        embedding.weights.show();
        //Merges merges;
        //merges.GetWords();
        return 0;
        std::vector<uint32_t> v;
        v = tokenizer.encode(request);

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