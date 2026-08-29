#include <iostream>
#include <fstream>
#include "Trie.h"
#include "DictionaryLoader.h"

// interactive cli based Trie autocomplete
// needs to load ton of words from a file first 


// int main(){
//     Trie trie;
//     trie.insert("apple");
//     trie.insert("application");
//     trie.insert("banana");
//     trie.insert("ape");
//     trie.insert("apartment");
//     trie.insert("banter");

//     std::string input;
//     while(true){
//         std::cout << "enter word : ";
//         std::getline(std::cin, input);

//         if(input == "exit"){
//             break;
//         }

//         auto results = trie.suggestions(input);

//         if(results.empty()) std::cout << "> no suggestions" << std::endl;

//         for(const auto& word : results){
//             std::cout << "> " << word << std::endl;
//         }
//     }
//     return 0;
// }

// how linker and compiler works together to make this work 
// dictionaryloader.h -> "this function exists"
// main.cpp -> please call it 
// dictionaryloader.cpp -> here is the actual function 
// linker -> executable 

int main(){
    Trie trie;
    DictionaryLoader loader;

    if(!loader.load("data/words.txt", trie)){
        std::cerr << "failed to load dictionary" << std::endl;
        return 1;
    }

    std::string input;

    while(true){
        std::cout << "enter word : ";
        std::getline(std::cin, input);

        if(input == "exit"){
            break;
        }

        if(input == ""){
            break;
        }

        auto results = trie.suggestions(input);

        if(results.empty()) std::cout << "> no suggestions" << std::endl;

        for(const auto& word : results){
            std::cout << "> " << word << std::endl;
        }
    }
    return 0;
}