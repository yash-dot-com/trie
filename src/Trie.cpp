// actual implementation of Trie class here
// <> for std headers 
// "" for user defined headers files
#include "Trie.h"
#include <iostream>

// creating anonymous namespace
// dfs only belongs to this file and cannot be imported into other files
// important change in dfs fn, now instead of iterating over all 26 characters
// we iterate over only the character present in the map
namespace {
    void dfs(
        TrieNode* node,
        std::string& current,
        std::vector<std::string>& result
    ){
        if(node->isEnd) result.push_back(current);

        // refactored after changing to unordered_map
        // for(int i=0; i<26; i++){
        //     if(node->children[i] != nullptr){
        //         char ch = 'a' + i;

        //         current.push_back(ch);

        //         dfs(
        //             node->children[i],
        //             current,
        //             result
        //         );

        //         current.pop_back();
        //     }
        // }

        // structured bindings 
        for(const auto& [ch, child] : node->children){
            current.push_back(ch);
            dfs(
                child,
                current,
                result
            );

            current.pop_back();
        }
    }
}

// implement the constructor
// :: tells TrieNode constructor belongs to TrieNode class
TrieNode::TrieNode(){
    isEnd = false;

    // after changing from vector to unordered_map we don't need to initialize the vector with nullptr
    // because map starts empty 

    // for(int i=0; i<26; i++){
    //     children[i] = nullptr;
    // }
}

// TrieNode Destructor 
TrieNode::~TrieNode(){
    // std::cout << "destroying node\n";c
}

// adding destructor 
// once trie goes out of the scope
// Destructor destroy entire tree 
// memory released 
// RAII : Resource Acquisition Is Initialization
// basically we are binding the life cycle of memory to the lifetime of the object
Trie::~Trie(){
    destroy(root);
}

// implementing trie 
Trie::Trie(){
    root = new TrieNode();
}

// need to rethink the insert function
bool Trie::insert(const std::string& word){
    // bool isValid = Trie::isValidWord(word);
    // if(!isValid) return;
    if(!isValidWord(word)) return false;

    TrieNode* node = root;

    for(char ch : word){
        // now we don't need to calculate index, we are using map
        // int index = ch - 'a';

        // if character node doesn't exists, create a new character node
        if(node->children.find(ch) == node->children.end()){
            node->children[ch] = new TrieNode();
        }

        // put new character in newly created node
        // get its reference to everytime to finally put node->isEnd = true
        node = node->children[ch];
    }

    // mark end of word by assigning node->isEnd = true
    node->isEnd = true;

    // return true, for successful insertion of word 
    return true;
}

// changed after refactoring to unordered map 
bool Trie::search(const std::string& word){
    TrieNode* node = root;

    for(char ch : word){
        // int index = ch - 'a';

        if(node->children.count(ch) == 0) return false;

        node = node->children[ch];
    }

    return node->isEnd;
}

bool Trie::startsWith(const std::string& prefix){
    TrieNode* node = root;

    for(char ch : prefix){
        // int index = ch - 'a';

        if(node->children.count(ch) == 0) return false;

        node = node->children[ch];
    }

    return true;
}

std::vector<std::string> Trie::suggestions(
    const std::string& prefix
){
    std::vector<std::string> result;

    TrieNode* node = root;

    for(char ch: prefix){
        // int index = ch - 'a';

        if(node->children.count(ch) == 0) return result;

        node = node->children[ch];
    }

    std::string current = prefix;
    dfs(node, current, result);

    return result;
}

// edge case, for "" loop runs zero times, so it returns true.
// api design lesson : a functions's return type can communicate whether an operation succeeded.
bool Trie::isValidWord(const std::string& word){
    // handling edge case 
    if(word.empty()) return false;
    for(char ch : word){
        // if word not between ascii range of small letters -> return false
        bool isLowercase = (ch >= 'a' && ch <= 'z');
        // if word is not whitespace, underscore, hyphen -> return false 
        bool isAllowedSymbol = (ch == ' ' || ch == '_' || ch == '-');

        if(!isLowercase && !isAllowedSymbol){
            return false;
        }
    }
    return true;
}

void Trie::destroy(TrieNode* node){
    // edge case, destroy(nullptr) 
    if(node == nullptr) return;
    // for every child 
    for(const auto& [character, child] : node->children){
        // destroy child recursively
        Trie::destroy(child);
    }
    // finally delete the node itself
    delete node;
}