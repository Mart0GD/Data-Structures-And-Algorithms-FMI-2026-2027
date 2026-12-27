#include <vector>
#include <string>
#include <climits>
#include <iostream>
#include <tuple>

using std::vector, std::string;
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

std::pair<vector<int>,vector<int>> djikstra(vector<vector<int>> matrix, int start)
{
    const int n = matrix.size();
    vector<int> pred(n);
    vector<int> d(n);
    vector<bool> used(n, false);
    
    for(int i = 0; i < n; ++i)
    {
        if(matrix[start][i] == X) pred[i] = -1;
        else pred[i] = start;

        d[i] = matrix[start][i];
    }

    used[start] = true;
    pred[start] = -1;

    while(true)
    {
        int selected = -1;
        int selected_d = X;
        for(int i = 0; i < n; ++i)
        {
            if(!used[i] && d[i] < selected_d)
            {
                selected_d = d[i];
                selected = i;
            }
        }

        if(selected == -1) break;
        used[selected] = true;

        for(int i = 0; i < n; ++i)
        {
            if(!used[i] && matrix[selected][i] != 0)
            {
                if(d[i] > d[selected] + matrix[selected][i])
                {
                    d[i] = d[selected] + matrix[selected][i];
                    pred[i] = selected;
                }
            }
        }
    }

    return {d,pred};
}

void print_path(vector<int>& pred, int index)
{
    if(pred[index] != -1) print_path(pred, pred[index]);
    std::cout << cities[index] << " ";    
}

int main(void)
{

    std::pair<vector<int>,vector<int>> res = djikstra(distances, 0);

    vector<int>& path = res.second;
    vector<int>& d = res.first;
    
    for(int i = 0; i < distances.size(); ++i)
    {
        if(d[i] == X) std::cout << "No path!";
        else
        {
            std::cout << "Distance to " << cities[i];
            std::cout << " is : " << d[i] << '\n';

            std::cout << "The path is: ";
            print_path(path, i);
            std::cout << '\n';
        }
    }   

    return 0;
}
