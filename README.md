# trie based autocomplete system 
- basic autocomplete done
- need to support lowercase letters, spaces, hyphen and underscores - implement isValidWord()

### level 3 : implementing isValidWord(const std::string& word)
- to check if a word contains valid characters, characters that are allowed by us
- Trie.h declaration 
- Trie.cpp implementation
- reject uppercase, digits, !, @, # 
- test apple, hello-world, user_name, ice cream
- where to use ? -> anything inserted in the tree must be valid, therefore this must be used inside the insert() fn 
- future question : should we silently ignore invalid input or raise an exception ? 
- accomplished!!!
- key learning : api design pattern - a function's return type can communicate whether it succeeded or not, see : Trie::isValidWord() implementation. 

### level 4 : memory safety 
- trace memory allocations in our program 
- identify memory leak 
- fix memory leak 
- using addressSanitizer to report memory leaks 
- AddressSanitizer is a debugging tool to check if our code is doing something unsafe
- Profiling is a debugging tool to check why the program is slow

- deleting child node, basically instead of just deleting the node, we first delete its children nodes then finally delete the node itself.
- this is important to avoid memory leak due to lost children nodes of a deleted node. 

- implementing void destroy(TrieNode* node) 

### RAII : resource acquisition is initialization 
- binds the life cycle of the memory / resource with the life cycle of the object created 
- acquisition : get / create resource like heap, file handle or a lock, inside an object's constructor 
- release : the system automatically frees / releases the resources inside the object's destructor when object goes out of scope 
- safety : cleanup happens automatically even the code exits early or throws an exception 
- used with files, mutexes, sockets, threads, memory 
```js
Trie constructed
    ↓
root allocated
    ↓
insert() allocates nodes
    ↓
Trie goes out of scope
    ↓
~Trie()
    ↓
destroy(root)
    ↓
entire tree released
```

### 
