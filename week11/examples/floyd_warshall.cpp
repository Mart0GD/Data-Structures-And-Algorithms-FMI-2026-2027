#include <vector>
#include <string>
#include <climits>
#include <iostream>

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


// Алгоритъмът е inplace, което значи че не заема допълнителна памет,
// а направо променя подадената матрица. Ако това не е желания ефект, трябва
// да се подаде копие!

// Сложност по време - O(n^3)
// Сложност по памет - O(n^2)
void floyd_warshall(vector<vector<int>>& matrix)
{
    // Идеята е да разгледаме разстоянията между всеки два град, чрез междинен град k
    // На всяка стъпка обновяваме разстоянията с новите знания от междинния град.
    // Така на n-тата стъпка имам акумулирани всички най-кратки пътища от градовете

    const int n = matrix.size();
    
    for(int k = 0; k < n; ++k)
    {
        // Тези два цикъла могат да бъдат разменени
        for(int i = 0; i < n; ++i)
        {
            for(int j = 0; j < n; ++j)
            {
                if(matrix[i][k] == X || matrix[k][j] == X) continue;

                if(matrix[i][j] > matrix[i][k] + matrix[k][j])
                {
                    matrix[i][j] = matrix[i][k] + matrix[k][j];
                    
                    std::cout
                    << "Update path from " << cities[i] << " to " << cities[j] << ". "
                    << "New path is: " << cities[i] << "->" << cities[k] << "->" << cities[j]
                    << " with distance " << matrix[i][j] << '\n'; 
                }    
            }
        }
    }
}

int main(void)
{
    floyd_warshall(distances);

    for(int i = 0; i < distances.size(); ++i)
    {
        for(int j = 0; j < distances.size(); ++j)
        {
            std::cout << "Min path from " << cities[i] << " to " << cities[j] << " is "
            << distances[i][j] << '\n';
        }
    }
    return 0;
}
