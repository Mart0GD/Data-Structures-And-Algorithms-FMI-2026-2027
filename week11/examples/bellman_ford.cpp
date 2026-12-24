#include <vector>
#include <string>
#include <climits>
#include <iostream>

using std::vector, std::string;
const int X = INT_MAX;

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

// Сложност по време - O(n^3)
// Сложност по памет - O(n^2 + n)
vector<int> bellman_ford(vector<vector<int>>& matrix, int start, bool& has_negative_cycle)
{
    // Минимални пътища от връх start до всеки друг
    int n = matrix.size();
    vector<int> distances(n);

    // Инициализираме масива с началните разстояния
    // от стартовия връх
    for(int i = 0; i < n; ++i) {
        distances[i] = matrix[start][i];
    }

    // В най-късия път ще има n - 1 ребра, тъй като има n върха.
    // Вече фиксирахме първите ребра, остават още n - 2 обхождания
    for(int k = 1; k <= n - 2; ++k)
    {
        // Работим спрямо неравенството на триъгълника
        // За всеки връх i проверяваме дали няма по-кратък път през други два 
        for(int i = 0; i < n; ++i)
        {
            for(int j = 0; j < n; ++j)
            {
                // Само ако има път!
                if(distances[j] == INT_MAX || matrix[j][i] == INT_MAX) continue;
                
                if(distances[i] > distances[j] + matrix[j][i])
                {
                    distances[i] = distances[j] + matrix[j][i];
                }
            }
        }
    }

    // Ако след n - 1 обхождания има път, който все още си смалява дължината,
    // това означава, че имаме отрицателен цикъл!
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            if(distances[j] == INT_MAX || matrix[j][i] == INT_MAX) continue;
                
            if(distances[i] > distances[j] + matrix[j][i])
            {
                has_negative_cycle = true;
                goto end;
            }
        }
    }

end:
    return distances;
}

int main(void)
{
    bool ncycle = false; 
    vector<int> shortest_paths_from_sofia = bellman_ford(distances, 0, ncycle);

    if(!ncycle)
    {   
        for(int i = 0; i < distances.size(); ++i)
        {
            std::cout << "Sofia-" << cities[i] << " = " << shortest_paths_from_sofia[i] << '\n';
        }
    }
    else
    {
        puts("Graph has negative cycle!");
    }
    
    return 0;
}
