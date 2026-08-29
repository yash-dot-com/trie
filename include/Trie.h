// interface / declaration of what this class provides 
// .header file as interface 
// .cpp file as the actual implementation 

#pragma once 
// tells compiler to include this header once per computation to avoid circular includes
#include <string>
#include <vector>
#include <unordered_map>

class TrieNode{
    public:
        // TrieNode* children[26];
        std::unordered_map<char, TrieNode*> children;
        bool isEnd;

        TrieNode();
        ~TrieNode();
};

class Trie{
    private:
        TrieNode* root;

    public:
        Trie();
        // adding destructor 
        ~Trie();
        void destroy(TrieNode* node);

        // v1 : insert returned void
        // v2 : insert returns false to indicate invalid words
        bool insert(const std::string& word);
        bool search(const std::string& word);
        bool startsWith(const std::string& prefix);
        std::vector<std::string> suggestions(const std::string& prefix);

        bool isValidWord(const std::string& word);

};