#pragma once

#include <string>
#include <iostream>

class prefix_tree{

    // won't support copying
    prefix_tree(prefix_tree& other);
    prefix_tree(prefix_tree&& other) noexcept;

    prefix_tree& operator=(prefix_tree& other);
    prefix_tree& operator=(prefix_tree&& other) noexcept;
public:

    prefix_tree() = default;
    prefix_tree(std::istream& is);

    ~prefix_tree() noexcept;

    void insert_word(std::string& word, std::size_t value);
    int  find(const std::string& word);

private:
    static const int LETTERS_COUNT = 26;

    struct node {
        node* children[LETTERS_COUNT]{};
        int value = -1;
    } root; 

    void clear(node *root);
};
