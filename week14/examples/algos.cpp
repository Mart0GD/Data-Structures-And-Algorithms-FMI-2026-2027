#include <vector>
#include <iostream>
#include <cassert>

template<typename T>
void swap(T& el1, T& el2)
{
    T tmp = el1;
    el1 = el2;
    el2 = tmp;
}

void insertion_sort(std::vector<int>& arr)
{
    if(arr.size() <= 1) return;

    for(int i = 1; i < arr.size(); ++i)
    {    
        int pos = i;
        int el = arr[i];
        
        while(pos > 0 && el < arr[pos - 1])
        {
            arr[pos] = arr[pos - 1];
            pos--;
        }
        arr[pos] = el;
    }
}


void selection_sort(std::vector<int>& arr)
{
    if(arr.size() <= 1) return;

    for(int i = 0; i < arr.size(); ++i)
    {
        int min = i;

        // Търсим минимален елемент
        for(int j = i + 1; j < arr.size(); ++j)
        {
            if(arr[min] > arr[j])
            {
                min = j;
            }
        }

        // Шаблонна функция за размяна
        swap<int>(arr[min], arr[i]);
    }
}

void bubble_sort(std::vector<int>& arr)
{
    if(arr.size() <= 1) return;

    bool swapped;
    for(int i = 0; i < arr.size(); ++i)
    {
        swapped = false;
        for(int j = 0; j < arr.size() - i - 1; ++j)
        {
            if(arr[j] <= arr[j + 1]) continue;

            swapped = true;
            swap<int>(arr[j], arr[j+1]);
        }
        
        // Масивът е сортиран 
        if(!swapped) break;
    }
}

void shell_sort(std::vector<int>& arr)
{
    int n = arr.size();

    // Започваме с голяма стъпка и се надяваме
    // да мръднем големите елементи назад
    for(int gap = n / 2; gap > 0; gap /= 2)
    {
        // Правим Insertion sort през конкретна стъпка
        for(int i = gap; i < n; ++i)
        {
            int pos = i;
            int el = arr[pos];

            while(pos >= gap && el < arr[pos - gap])
            {
                arr[pos] = arr[pos - gap];
                pos -= gap;
            }
            arr[pos] = el;
        }
    }
}

void shake_sort(std::vector<int>& arr)
{
    int n = arr.size();
    
    bool swapped = true;
    int lo = 0;
    int hi = n - 1;
    
    while(swapped)
    {
        swapped = false;

        for(int i = 0; i < hi; ++i)
        {
            if(arr[i] > arr[i+1])
            {
                swap<int>(arr[i], arr[i+1]);
                swapped = true;
            }
        }

        if(!swapped) break;

        swapped = false;
        --hi;

        for(int i = hi - 1; i >= lo; --i)
        {
            if(arr[i] > arr[i + 1])
            {
                swap<int>(arr[i], arr[i+1]);
                swapped = true;
            }
        }

        ++lo;
    }
}

void quick_sort(std::vector<int>& arr, int l, int r)
{
    int i, j, x;
    i = l;
    j = r;
    x = arr[r];

    // Правим partion (може да е отделна функция)
    do {
        while (x > arr[i]) i++;
        while (x < arr[j]) j--;

        // Срещнали сме грешени елементи => разменяме
        if (i <= j) {
            swap<int>(arr[i], arr[j]);
            i++;
            j--;
        }
    } while (j >= i);

    // Преместваме интервала рекурсивно
    if (j > l) quick_sort(arr,l, j);
    if (i < r) quick_sort(arr,i, r); 
} 

void comb_sort(std::vector<int>& arr)
{
    size_t n     = arr.size();
    size_t gap   = n;
    bool swapped = true;

    // Докато не е сортирано и дупката не е 1
    while (gap != 1 || swapped == true)
    {
        // Изчисляваме прехода 
        gap = (size_t)(gap*0.76923076923);
        if(gap < 1) gap = 1; // при грешка в закръглянето
        
        swapped = false;

        // Сравняваме
        for (size_t i = 0; i < n - gap; i++)
        {
            if (arr[i] > arr[i+gap])
            {
                swap(arr[i], arr[i+gap]);
                swapped = true;
            }
        }
    }
}

void sift(std::vector<int>& a, int i, int n)
{
    int x = a[i];
    int child;
    
    while ((child = 2 * i + 1) < n)
    {
        if (child + 1 < n && a[child + 1] > a[child]) child++;
        if (a[child] <= x) break;

        a[i] = a[child];
        i = child;
    }
    
    a[i] = x;
}

void hsort(std::vector<int>& a)
{
    int n = a.size();
    
    // Heapify -> правим масива max heap
    for (int i = n / 2 - 1; i >= 0; i--) sift(a, i, n);

    // Използваме своиството на max_heap.
    // Най-големият е отгоре!
    for (int end = n - 1; end > 0; end--) {
        swap<int>(a[0], a[end]);
        sift(a, 0, end);
    }
}


void counting_sort(std::vector<int>& arr)
{
    if(arr.empty()) return;
    
    const size_t n = arr.size();
    int max_val = arr[0];
        
    std::vector<int> result(n);

    // Вземаме максималната стойност
    for(int i = 0; i < n; ++i)
        max_val = std::max(max_val, arr[i]);

    // Броим срещите на числата
    std::vector<int> cnt_arr(max_val + 1, 0);
    for(int i = 0; i < n; ++i)
        cnt_arr[arr[i]]++;

    // Изчисляваме префиксните суми -> Индексите 
    for(int i = 1; i <= max_val; ++i)
        cnt_arr[i] += cnt_arr[i - 1];

    // Задаваме стойности на изходния масив
    for(int i = n - 1; i >= 0; --i)
    {
        size_t index = --cnt_arr[arr[i]];
        result[index] = arr[i];
    }

    std::swap(arr,result);
}

void counting_sort_r(std::vector<int>& arr, int exp)
{
    if(arr.empty()) return;
    assert(exp > 0);

    // Само 10 числа
    int cnt[10] = {0};
    const int n = arr.size();

    std::vector<int> res(n);

    for(int i = 0; i < n; ++i)
    {
        cnt[(arr[i] / exp) % 10]++;
    }

    for(int i = 1; i < 10; ++i)
    {
        cnt[i] += cnt[i - 1];
    }
    
    for(int i = n - 1; i >= 0; --i)
    {
        int index = --cnt[(arr[i] / exp) % 10];
        res[index] = arr[i];
    }

    std::swap(res,arr);
}

void radix_sort(std::vector<int>& arr)
{
    if(arr.empty()) return;

    int max_num = arr[0];
    for(int i = 1; i < arr.size(); ++i)
        max_num = std::max(max_num, arr[i]);

    for(int exp = 1; max_num / exp > 0; exp *= 10)
        counting_sort_r(arr, exp);
}

void merge(std::vector<int>& arr, int left, int mid, int right)
{                         
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        
        if (L[i] <= R[j]) arr[k] = L[i++];
        else              arr[k] = R[j++];
        
        k++;
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void ms_wrapper(std::vector<int>& arr, int left, int right){
    
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    // Рекурсивна стъпка
    ms_wrapper(arr, left, mid);
    ms_wrapper(arr, mid + 1, right);
    
    merge(arr, left, mid, right);
}

void merge_sort(std::vector<int>& arr)
{
    ms_wrapper(arr, 0, arr.size() - 1);
}


int main(void)
{
    std::vector<int> test = {4,3,1,2,15,7,1};

    // 1. Insertion sort
    // insertion_sort(test);

    // 2. Selection sort
    // selection_sort(test);

    // 3. Bubble sort
    // bubble_sort(test);

    // 4. Shell sort
    // shell_sort(test);

    // 5. Shake sort
    // shake_sort(test);

    // 6. Quick sort
    // quick_sort(test, 0, test.size() - 1);

    // 7. Combination sort
    // comb_sort(test);

    // 8. Heap sort
    // hsort(test);

    // 9. Counting sort
    // counting_sort(test);

    // 10. Radix sort
    // radix_sort(test);

    // 11. Merge sort
    merge_sort(test);
    
    for(int i = 0; i < test.size(); ++i)
    {
        std::cout << test[i] << ' ';
    }
    std::cout << std::endl;
    return 0;
}
