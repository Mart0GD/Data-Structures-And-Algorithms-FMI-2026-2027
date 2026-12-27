#ifndef __AVL_HPP_INCLUDED__
#define __AVL_HPP_INCLUDED__

#include <stdint.h>
#include <algorithm>
#include <stdexcept>
#include <ostream>
#include <queue>
#include <assert.h>

namespace chaos{

template<typename T>
class AVL {

    /*
    *   The tree node...
    *   It contains information about the weight and height of the subtree. 
    * 
    *   I tried to hide the Balance Factor bits inside the memory address of one of the children
    *   but it proved to cumbersome...
    */
    struct Node
    {
        T       data;
        int32_t height; // --> height of the underlaying sub-tree
        int32_t size;   // --> weight of the underlaying sub-tree   (both inclusive of the root)

        Node*   left;
        Node*   right;

        Node(const T& data, Node* left = nullptr, Node* right = nullptr)
            : data(data), left(left), right(right), size(1), height(0) {}

        void   update();    // --> update method for the size and height
        int8_t bf() const;  // --> calculates the Balance Factor (+1 for left and -1 for right)
    };
public:

    // #### Object Lifecycle ####

    AVL();

    AVL(const AVL&);
    AVL& operator=(const AVL&);

    AVL(AVL&&) noexcept;
    AVL& operator=(AVL&&) noexcept;

    ~AVL() noexcept;

    /*
    *   Iterative version of the normal BST find method
    */
    bool        find(const T& val)      const;

    /* 
    *   Returns the element at the provided index (zero based). 
    *   Exception if out of bounds.
    */
    const T&    select(uint32_t index)  const;

    /* 
    *   Returns the index of the element. 
    *   Exception on non existent element
    */
    uint32_t    get_index(const T& val) const;

    /*
    *   Inserting operation, which leaves the tree balanced 
    */
    void        insert(const T& val)    { insert(root, val); }

    /*
    *   Removes the provided element and returns true on succession
    */
    bool        remove(const T& val);

    /*
    *   Removes the element at the provided position 
    */
    bool        remove_at(uint32_t index);

    /*
    *   Prints the tree structures using a BFS (Breadth First Search) approach
    */
    void print_bfs(std::ostream& os) const;

    inline bool empty() const { return root == nullptr; }

private:

    // #### Recursion Wrappers ####

    void insert(Node*& root, const T& val);
    void balance(Node*& root);

    void remove(Node*& root, const T& val, bool& deleted);
    void remove_at(Node*& root, uint32_t index, bool& deleted);

    /*
    *   Standard Left and Right Roatations which call update on the rotated nodes
    */
    void rotate_left(Node*& root);
    void rotate_right(Node*& root);

    // #### Lifecycle Helpers ####

    Node* copy(Node* root);
    void  clear(Node* root) noexcept;

private:
    Node* root;
};

#include "AVL.inl"

};

#endif