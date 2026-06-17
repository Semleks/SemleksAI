#include <iostream>
#include "semleks/Tokenizer.h"

#include "../Merges/Merges.h"

int main() {
    std::cout << "Hello, bro! It's SemleksAI. You can write ur questions:" << std::endl;

    while (true) {
        std::string request;
        std::cout << "You: ";
        std::getline(std::cin, request);

        std::cout << std::endl;

        Merges merges;
        merges.GetWords();
        //Tokenizer* tokenizer;
    }
}