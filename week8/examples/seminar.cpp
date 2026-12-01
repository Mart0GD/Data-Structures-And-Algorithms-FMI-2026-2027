
// 589. N-ary Tree Preorder Traversal

class Solution1 {
public:
    vector<int> preorder(Node* root) {
        std::vector<int> nodes;
        preorder(root, nodes);
        return nodes;
    }

    void preorder(Node* root, std::vector<int>& nodes){
        if(!root) return;

        nodes.push_back(root->val);
        for(Node* child: root->children){
            preorder(child, nodes);
        }
    }
};

// 590. N-ary Tree Postorder Traversal

class Solution2 {
public:
    vector<int> postorder(Node* root) {
        std::vector<int> nodes;
        traverse(root, nodes);
        return nodes;
    }

    void traverse(Node* root, vector<int>& nodes){
        if(!root) return;

        for(Node* child: root->children){
            traverse(child, nodes);
        }
        nodes.push_back(root->val);
    }
};

// 429. N-ary Tree Level Order Traversal

class Solution3 {
public:
    vector<vector<int>> levelOrder(Node* root) {
        std::vector<std::vector<int>> levels;
        if (!root) return levels;

        std::queue<Node*> front;
        front.push(root);
        front.push(nullptr);

        std::vector<int> level;
        while (true)
        {
            Node* curr = front.front();
            front.pop();

            if (!curr)
            {
                levels.push_back(std::move(level));
                level.clear();
                if (front.empty()) break;
                front.push(nullptr);
            }
            else
            {
                level.push_back(curr->val);
                for (Node* child : curr->children)
                    front.push(child);
            }
        }
        return levels;
    }
};


// 116. Populating Next Right Pointers in Each Node

class Solution4 {
public:
    Node* connect(Node* root) {
        if(!root) return nullptr;

        std::queue<Node*> front;
        front.push(root);
        front.push(nullptr);

        while(true)
        {
            Node* curr = front.front(); front.pop();

            if(!curr)
            {
                if(front.empty()) break;
                front.push(nullptr);
            }
            else{
                if(!front.empty() && front.front() != nullptr){
                    curr->next = front.front();
                }

                if(curr->left) front.push(curr->left);
                if(curr->right) front.push(curr->right);
            }
        }

        return root;
    }
};


// 662. Maximum Width of Binary Tree

class Solution5 {
public:
    int widthOfBinaryTree(TreeNode* root) {
        std::deque<std::pair<const TreeNode*, long long>> itt;
        itt.push_back({root, 0});
        itt.push_back({nullptr, 0});

        int max = 1;
        while(true)
        {
            std::pair<const TreeNode*, int> curr = itt.front();
            itt.pop_front();

            if(!curr.first)
            {
                if(itt.empty()) break;
                int length = itt.back().second - itt.front().second + 1;

                if(max < length) 
                {
                    max = length;
                }

                itt.push_back({nullptr, 0});
            }
            else
            {
                if(curr.first->left)  itt.push_back({curr.first->left, (long long)2 * curr.second + 1});
                if(curr.first->right) itt.push_back({curr.first->right, (long long)2 * curr.second + 2});
            }
        }
    
        return max;
    }
};

// 1609. Even Odd Tree

class Solution6 {
public:
    bool isEvenOddTree(TreeNode* root) {

        std::queue<TreeNode*> front;
        front.push(root);

        bool even = true;
        while(!front.empty())
        {
            int size = front.size();
            int prev = even ? INT_MIN : INT_MAX;

            for(int i = 0; i < size; ++i)
            {
                const TreeNode* curr = front.front();
                front.pop();

                int val = curr->val;
                if(even)
                {
                    if(val % 2 == 0 || val <= prev) return false;
                }
                else 
                {
                    if(val % 2 != 0 || val >= prev) return false;
                }

                prev = val;

                if(curr->left) front.push(curr->left);
                if(curr->right) front.push(curr->right);
            }
            
            even = !even;
        }

        return true;
    }
};
