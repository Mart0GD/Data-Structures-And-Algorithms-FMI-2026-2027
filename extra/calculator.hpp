#include <stack>
#include <sstream>
#include <iostream>
#include <string>
#include <cassert>

enum type
{
    T_UNKNOWN = -1,
    
    T_LITERAL,
    
    T_SUM_B,
    T_SUM_U,

    T_SUB_U,
    T_SUB_B,
    
    T_MULT,
    T_DIV,
    T_MOD,
    
    T_OPEN_BRACE,
    T_CLOSE_BRACE,

    T_TYPES_CNT
};

struct token
{
    double value;
    type   t;
};

class calculator {

    struct node
    {
        char  data;
        node* next;
        node* prev;

        node(char data, node* next = nullptr, node* prev = nullptr)
            : data(data), next(next), prev(prev) {};
    };

public:

    calculator(const std::string& expr = "");

    calculator(const calculator&);
    calculator& operator=(const calculator&);

    ~calculator() noexcept { exit(); }


    void type(char c);
    bool delete_c();

    void left();
    void right();
    void reset();

    int eval() const;
    void exit() noexcept;

    void print() const;
    
private:

    bool valid(char c) const;
    inline bool empty() const { return sentinel.next == &sentinel && sentinel.prev == &sentinel; }
    void copy(const calculator& other);

    token parse_token(node*& itt, bool prev) const ;
    void  calculate(std::stack<int>& operands, enum type opp) const;
    int   priority(enum type opp) const;
    
    node sentinel;
    node* curr;
};
