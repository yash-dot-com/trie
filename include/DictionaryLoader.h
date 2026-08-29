// import words.txt and create trie 
#pragma once
#include <string>
#include "Trie.h"

class DictionaryLoader{
    public:
        bool load(const std::string& filename, Trie& trie);
};