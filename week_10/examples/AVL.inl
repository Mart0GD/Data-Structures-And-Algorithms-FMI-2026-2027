#include "AVL.hpp"
using namespace chaos;

// ######### NODE IMPLEMENTATION #########

template<typename T>
void AVL<T>::Node::update()
{
    int32_t l_height = left  ? left->height  : -1;
    int32_t r_height = right ? right->height: -1;

    height = 1 + std::max(l_height, r_height);

    int32_t l_size = left ? left->size : 0;
    int32_t r_size = right ? right->size : 0;

    size = 1 + l_size + r_size;
}

template<typename T>
int8_t AVL<T>::Node::bf() const
{
    int32_t l_height = left  ? left->height  : -1;
    int32_t r_height = right ? right->height : -1;

    return l_height - r_height;
}


// ######### AVL LIFE CYCLE #########

template<typename T>
AVL<T>::AVL() : root(nullptr) {};

template<typename T>
AVL<T>::AVL(const AVL& other)
{
    root = copy(other.root); 
}

template<typename T>
AVL<T>& AVL<T>::operator=(const AVL& other)
{
    if (this != &other)
    {
        AVL<T> copy(other);
        *this = std::move(copy);
    }

    return *this;
}

template<typename T>
AVL<T>::AVL(AVL&& other) noexcept
{
    this->root = other.root;
    other.root = nullptr;
}

template<typename T>
AVL<T>& AVL<T>::operator=(AVL&& other) noexcept
{
    if(this != &other)
    {
        std::swap(root, other.root);
    }

    return *this;
}

template<typename T>
AVL<T>::~AVL() noexcept { clear(root); }

template<typename T>
void AVL<T>::clear(Node* root) noexcept
{
    if(root)
    {
        clear(root->left);
        clear(root->right);
        delete root;
    }
}

template<typename T>
typename AVL<T>::Node* AVL<T>::copy(Node* root)
{
    if(!root) return nullptr;

    Node* curr = new Node(root->data);
    curr->height = root->height;
    curr->size = root->size;

    try
    {
        curr->left  = copy(root->left);
        curr->right = copy(root->right);
    }
    catch(...)
    {
        clear(curr);
        throw;
    }
    
    return curr;
}

// ######### IMPLEMENTATION #########

template<typename T>
bool AVL<T>::find(const T& val) const {
    Node* curr = root;
    while(curr)
    {
        if(curr->data == val) return true;
        curr = curr->data > val ? curr->left : curr->right;
    }

    return false;
}

template<typename T>
const T& AVL<T>::select(uint32_t index)  const
{
    Node* curr = root;

    while (curr)
    {
        uint32_t curr_index = curr->left ? curr->left->size : 0;

        if(index < curr_index)  curr = curr->left;
        else if(index > curr_index)  
        {
            index -= (curr_index + 1);
            curr = curr->right;
        }
        else return curr->data;
    }
    
    throw std::out_of_range("Invalid index!");
}

template<typename T>
uint32_t AVL<T>::get_index(const T& val) const
{
    Node* curr = root;
    uint32_t index_accumulator = 0;

    while (curr)
    {
        if (val < curr->data) curr = curr->left;
        else if (val > curr->data)
        {
            uint32_t left_size = curr->left ? curr->left->size : 0;
            index_accumulator += left_size + 1; 
            curr = curr->right;
        }
        else return index_accumulator + (curr->left ? curr->left->size : 0);
    }

    throw std::invalid_argument("Element not found!");
}

template<typename T>
void AVL<T>::insert(Node*& root, const T& val)
{
    if(!root)
    {
        root = new Node(val);
        return;
    }

    if(root->data > val)    insert(root->left, val);
    else                    insert(root->right, val);

    root->update();
    balance(root);
}

template<typename T>
bool AVL<T>::remove(const T& val)
{
    bool deleted = false;
    remove(root, val, deleted);
    return deleted;
}

template<typename T>
void AVL<T>::remove(Node*& root, const T& val, bool& deleted)
{
    if(!root) return;

    if(root->data < val) remove(root->right, val, deleted);
    else if(root->data > val) remove(root->left, val, deleted);
    else{
        deleted = true;

        if(!root->left)
        {
            Node* tmp = root;
            root = root->right;
            delete tmp;
        }
        else if (!root->right){
            Node* tmp = root;
            root = root->left;
            delete tmp;
        }
        else{
            Node* smallest = root->right;
            while(smallest->left) smallest = smallest->left;

            root->data = smallest->data;

            bool dummy;
            remove(root->right, smallest->data, dummy);
        }
    }

    if(root && deleted)
    {
        root->update();
        balance(root);
    }
}

template<typename T>
bool AVL<T>::remove_at(uint32_t index)
{
    bool deleted = false;
    remove_at(root, index, deleted);
    return deleted;
}

template<typename T>
void AVL<T>::remove_at(Node*& root, uint32_t index, bool& deleted)
{
    if(!root) return;

    int32_t curr_index = root->left ? root->left->size : 0;

    if(index < curr_index) remove_at(root->left, index, deleted);
    else if(index > curr_index) 
    {
        int32_t to_remove = curr_index + 1;
        remove_at(root->right, index - to_remove, deleted);
    }
    else{
        deleted = true;

        if(!root->left)
        {
            Node* keep = root;
            root = root->right;
            delete keep;
        }
        else if (!root->right)
        {
            Node* keep = root;
            root = root->left;
            delete keep;
        }
        else{
            Node* smallest = root->right;
            while(smallest->left) smallest = smallest->left;

            root->data = smallest->data;

            bool dummy;
            remove_at(root->right,0, dummy);
        }
    }

    if(root && deleted)
    {
        root->update();
        balance(root);
    }
}

template<typename T>
void AVL<T>::balance(Node*& root)
{
    if(root->bf() == 2) // left side is heavy
    {
        if(root->left->bf() >= 0)
        {
            //      *
            //   *
            //*
            rotate_right(root);
        }
        else 
        {
            //      *
            //   *
            //      *
            rotate_left(root->left);
            rotate_right(root);
        }
    }
    else if(root->bf() == -2) // right side is heavy
    {
        if(root->right->bf() <= 0)
        {
            // *
            //   *
            //     *
            rotate_left(root);
        }
        else{
            // *
            //   *
            //*
            rotate_right(root->right);
            rotate_left(root);
        }
    }
}

template<typename T>
void AVL<T>::rotate_left(Node*& root)
{
    assert(root && root->right);

    Node* temp = root->right;
    root->right = temp->left;
    temp->left = root;
    root = temp;

    root->left->update();
    root->update();
}

template<typename T>
void AVL<T>::rotate_right(Node*& root)
{
    assert(root && root->left);

    Node* temp = root->left;
    root->left = temp->right;
    temp->right = root;
    root = temp;

    root->right->update();
    root->update();
}

template<typename T>
void AVL<T>::print_bfs(std::ostream& os) const
{   
    if(!root) return;
    
    std::queue<Node*> front;
    front.push(root);
    front.push(nullptr);

    while (true)
    {
        Node* curr = front.front();
        front.pop();
        
        if(curr == nullptr)
        {
            os << '\n';
            if(front.empty()) break;
            front.push(nullptr);
        }
        else {
            if(curr->left) front.push(curr->left);
            if(curr->right) front.push(curr->right);

            os << curr->data << ' ';
        }
    }
}