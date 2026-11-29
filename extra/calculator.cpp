#include "calculator.hpp"

calculator::calculator(const std::string& expr)
    : sentinel(' ', &sentinel, &sentinel)
    , curr(&sentinel)
{
    for(char c : expr)
    {
        if(c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
        type(c);
    }
}


calculator::calculator(const calculator& other)
    : calculator()
{
    // will call destructor 
    copy(other);
}

calculator& calculator::operator=(const calculator& other)
{
    if(this != &other)
    {
        // weak safety
        exit();
        copy(other);
    }

    return *this;
}

void calculator::copy(const calculator& other)
{
    assert(empty());

    node* itt = other.sentinel.next;
    while(itt != &other.sentinel)
    {
        type(itt->data);
        itt = itt->next;
    }

    // copy the cursor location
    reset();
    for(node* p = other.curr; p != &other.sentinel; p = p->next)
        left();
}    

void calculator::type(char c)
{
    if(!valid(c)) throw std::invalid_argument("Unknown symbol!");
    
    node* new_n = new node (c, curr, curr->prev);
    new_n->next->prev = new_n;
    new_n->prev->next = new_n;
}

bool calculator::delete_c()
{
    if(curr->prev == &sentinel) return false;

    node* keep = curr->prev;

    keep->prev->next = keep->next;
    keep->next->prev = keep->prev;

    delete keep;
    return true;
}

void calculator::left()
{
    if(curr->prev == &sentinel) return;
    curr = curr->prev;
}

void calculator::right()
{
    if(curr == &sentinel) return;   // курсорът вече е в края
    curr = curr->next;
}

void calculator::reset()
{
    curr = &sentinel;
}

int calculator::eval() const
{
    if(empty()) throw std::runtime_error("Empty expression!");
    
    std::stack<enum type> operators;
    std::stack<int>  operands;

    node* itt = sentinel.next;
    bool prev = false; // false -> symb, true -> number
    
    while(itt != &sentinel)
    {
        token curr = parse_token(itt, prev);

        switch (curr.t)
        {
            case T_LITERAL:
            {
                operands.push(curr.value);
                prev = true;
                continue;
            }break;

            case T_OPEN_BRACE:
            {
                operators.push(curr.t);
                prev = false;
            }break;

            case T_CLOSE_BRACE:
            {
                while(!operators.empty() && operators.top() != T_OPEN_BRACE)
                {
                    enum type opp = operators.top();
                    operators.pop();

                    calculate(operands, opp);
                }

                if(operators.empty())
                {
                    throw std::runtime_error("No opening brace!");
                }

                operators.pop();
                prev = true;
            } break;

            case T_UNKNOWN:
            {
                throw std::runtime_error("Unknown symbol!");
            } break;

            default:
            {
                enum type curr_opp = curr.t;
            
                while(!operators.empty())
                {
                    int priority1 = priority(operators.top());
                    int priority2 = priority(curr_opp);
                    
                    if(priority2 > priority1) break;
                    if(priority2 == priority1 && (curr_opp == T_SUM_U || curr_opp == T_SUB_U)) break;

                    enum type opp = operators.top();
                    operators.pop();
                    
                    calculate(operands, opp);
                }

                operators.push(curr_opp);
                prev = false;
            } break;
        }

        itt = itt->next;
    }    

    while(!operators.empty())
    {
        enum type opp = operators.top();
        operators.pop();

        if(opp == T_OPEN_BRACE) throw std::runtime_error("No closing brace!");

        calculate(operands, opp);
    }

    if(operands.size() != 1) throw std::runtime_error("Invalid expression!");

    return operands.top();
}

void calculator::exit() noexcept
{
    node* itt = sentinel.next;
    while(itt != &sentinel)
    {
        node* keep = itt;
        itt = itt->next;

        delete keep;
    }

    sentinel.next = &sentinel;
    sentinel.prev = &sentinel;
    curr = &sentinel;
}


bool calculator::valid(char c) const
{    
    bool is_symb = c == '+' || c == '-'             ||
                   c == '*' || c == '/' || c == '%' ||
                   c == '(' || c == ')';

    bool is_num = c >= '0' && c <= '9';
    return is_num || is_symb;
}

void calculator::print() const
{
    node* itt = sentinel.next;
    while(itt != &sentinel)
    {
        std::cout << itt->data << ' ';
        itt = itt->next;
    }

    std::cout << std::endl;
}

token calculator::parse_token(node*& itt, bool prev) const
{
    token tkn;

    if(itt->data >= '0' && itt->data <= '9')
    {
        int number = 0;
        while (itt != &sentinel && itt->data >= '0' && itt->data <= '9')
        {
            number = number * 10 + (itt->data - '0');
            itt = itt->next;
        }

        tkn.t = T_LITERAL;
        tkn.value = number;

        return tkn;
    }

    switch(itt->data)
    {
        case '+':
        {
            if(prev == false) tkn.t = T_SUM_U;
            else              tkn.t = T_SUM_B;
        } break;

        case '-':
        {
            if(prev == false) tkn.t = T_SUB_U;
            else              tkn.t = T_SUB_B;
        }break;

        case '*':
        {
            tkn.t = T_MULT;
        } break;

        case '/':
        {
            tkn.t = T_DIV;
        } break;

        case '%':
        {    
            tkn.t = T_MOD;
        } break;

        case '(':
        {
            tkn.t = T_OPEN_BRACE;
        } break;

        case ')':
        {
            tkn.t = T_CLOSE_BRACE;
        } break;

        default:
            throw std::runtime_error("Unknown symbol!");
        break;
    }
    
    return tkn;
}

void  calculator::calculate(std::stack<int>& operands, enum type opp) const
{
    switch(opp)
    {
        case T_SUM_U:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
        } break;

        case T_SUM_B:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int b = operands.top(); operands.pop();
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int a = operands.top(); operands.pop();

            operands.push(a + b);
        } break;

        
        case T_SUB_B:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int b = operands.top(); operands.pop();
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int a = operands.top(); operands.pop();

            operands.push(a - b);
        } break;

        
        case T_SUB_U:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int num = operands.top(); operands.pop();
            
            operands.push(-num);
        } break;

        
        case T_MULT:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int b = operands.top(); operands.pop();
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int a = operands.top(); operands.pop();

            operands.push(a * b);
        } break;

        case T_DIV:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int b = operands.top(); operands.pop();
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int a = operands.top(); operands.pop();

            if(b == 0) throw std::runtime_error("Division by zero!");
            
            operands.push(a / b);
        } break;

        
        case T_MOD:
        {
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int b = operands.top(); operands.pop();
            if(operands.empty()) throw std::runtime_error("Not enough arguments!");
            int a = operands.top(); operands.pop();

            if(b == 0) throw std::runtime_error("Division by zero!");
            
            operands.push(a % b);
        } break;

        default:
            throw std::runtime_error("Unknown operator!");
        break;
    }
}

int   calculator::priority(enum type opp) const 
{
    switch(opp)
    {
        case T_SUM_U:
        case T_SUB_U:
        return 20;
        
        case T_MULT:
        case T_DIV:
        case T_MOD:
        return 10;

        case T_SUB_B:
        case T_SUM_B:
        return 5;

        default: return 0;
    }
}
