// implement the dictionary loader  
// opens the file 
// reads the words 
// inserts into the trie

#include "DictionaryLoader.h"
#include <fstream>
#include <iostream>

// last work, changed the insert mechanism to not silently ignore invalid words
// instead now it prints out a warning and skips invalid words
bool DictionaryLoader::load(
    const std::string& filename,
    Trie& trie
){
    using namespace std;
    std::ifstream file(filename);

    if(!file.is_open()){
        return false;
    }

    std::string word;

    while(std::getline(file, word)){
        if(!trie.insert(word)){
            cout << "invalid word ignored : " << word << '\n';
            continue;
        }
    }

    return true;
}
