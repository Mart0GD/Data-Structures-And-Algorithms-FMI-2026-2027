#include "prefix_tree.hpp"

prefix_tree::prefix_tree(std::istream& is){

    std::string buffer;
    std::size_t number;

    while (is >> std::ws, is.peek() != EOF)
    {
        try {  

            is >> buffer;
            is >> number;
            if(!is) throw std::invalid_argument("invalid input!");
            insert_word(buffer, number); 
        }
        catch(...) { clear(&root); throw;}
    }
    
}

prefix_tree::~prefix_tree() noexcept{
    clear(&root);
}

void prefix_tree::clear(node *root){
    for(int i = 0; i < LETTERS_COUNT; ++i){
        if(!root->children[i]) continue;

        clear(root->children[i]);
        delete root->children[i]; root->children[i] = nullptr;
    }
}

void prefix_tree::insert_word(std::string& word, std::size_t value){
    node *curr = &root;
    for(int i = 0; i < word.length(); ++i){
        if(word[i] < 'a' && word[i] > 'z') throw std::invalid_argument("invalid word!");

        if(curr->children[word[i] - 'a']){
            curr = curr->children[word[i] - 'a'];
        }
        else{
            curr->children[word[i] - 'a'] = new node();
            curr = curr->children[word[i] - 'a'];
        }
    }

    curr->value = value;
}

int prefix_tree::find(const std::string& word){

    node* curr = &root;
    for(int i = 0; i < word.length(); ++i){
        if(word[i] < 'a' && word[i] > 'z') throw std::invalid_argument("invalid word!");

        if(!curr->children[word[i] - 'a']) return -1;

        curr = curr->children[word[i] - 'a'];
    }

    return curr->value;
}