#include <vector>
#include <string>
#include <climits>
#include <iostream>
#include <queue>

using std::vector, std::string, std::queue;
const int X = 10000; // голяма стойност < INT_MAX / 2

vector<string> cities =
{
    "Sofia",
    "Plovdiv",
    "Yambol",
    "Blagoevgrad",
    "Dupnica",
    "Pernik",
    "Pleven",
    "Ruse",
    "Varna",
    "Burgas"
};

vector<vector<int>> distances =
{
    // Sof  Plo  Yam  Bla  Dup  Per  Ple  Rus  Var  Bur
    {    0, 145,   X,   X,   X,  30, 170,   X,   X,   X }, // Sofia
    {  145,   0, 160, 190,   X,   X, 195,   X,   X, 250 }, // Plovdiv
    {    X, 160,   0,   X,   X,   X,   X,   X,   X,  95 }, // Yambol
    {    X, 190,   X,   0,  35,   X,   X,   X,   X,   X }, // Blagoevgrad
    {    X,   X,   X,  35,   0,  45,   X,   X,   X,   X }, // Dupnica
    {   30,   X,   X,   X,  45,   0,   X,   X,   X,   X }, // Pernik
    {  170, 195,   X,   X,   X,   X,   0, 150, 300,   X }, // Pleven
    {    X,   X,   X,   X,   X,   X, 150,   0, 200,   X }, // Ruse
    {    X,   X,   X,   X,   X,   X, 300, 200,   0, 130 }, // Varna
    {    X, 250,  95,   X,   X,   X,   X,   X, 130,   0 }  // Burgas
};

void full_dfs(vector<bool>& used, vector<int>& path, int index)
{
    used[index] = true;
    path.push_back(index);

    if(path.size() == cities.size())
    {
        for(int i = 0; i < path.size(); ++i)
        {
            std::cout << cities[path[i]] << " ";
        }
        std::cout << '\n';
    }
    else
    {        
        for(int i = 0; i < distances.size(); ++i)
        {
            if(!used[i] && distances[index][i] != X)
            {
                full_dfs(used, path, i);
            }
        }
    }
    
    used[index] = false;
    path.pop_back();
}

void print_dfs()
{
    vector<bool> used(cities.size(), false);
    vector<int> path;

    full_dfs(used, path, 0);
}

void print_bfs(int start)
{
    queue<int> front;
    vector<bool> used(cities.size(), false);
    
    front.push(start);
    used[start] = true;

    while(!front.empty())
    {
        int current = front.front();
        front.pop();

        std::cout << cities[current] << " ";
        for(int i = 0; i < distances.size(); ++i)
        {
            if(!used[i] && distances[current][i] != X)
            {
                front.push(i);
                used[i] = true;
            }
        }
    }
}

int main(void)
{
    //print_dfs();
    print_bfs(0);

    return 0;
}
