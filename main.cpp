#include <iostream>
#include "semleks/Tokenizer.h"

#include "../Merges/Merges.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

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

        for (int i = 0; i < v.size(); i++) {
            std::cout << v[i] << " ";
        }

        std::cout << std::endl;
    }
}