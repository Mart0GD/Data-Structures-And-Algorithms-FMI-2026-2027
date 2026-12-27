#include <algorithm>
#include <list>
#include <vector>

using namespace std;

class ChainingSet
{
    vector<list<int>> buckets;
    int count = 0;

    list<int>& bucket(int key) { return buckets[(unsigned)key % buckets.size()]; }

    void rehash(int newSize)
    {    
        vector<list<int>> old(newSize);
        swap(old, buckets);
        
        for (list<int>& b : old)
            for (int key : b)
                bucket(key).push_front(key);  
    }

public:
    ChainingSet() : buckets(7) {}

    bool contains(int key)
    {
        list<int>& b = bucket(key);
        return find(b.begin(), b.end(), key) != b.end();
    }

    void insert(int key)
    {
        if (contains(key)) return;
        
        if (count + 1 > (int)buckets.size())   // load factor >= 1.0
        {
            rehash(2 * buckets.size() + 1);
        }
        
        bucket(key).push_front(key);
        count++;
    }

    void erase(int key)
    {
        if (!contains(key)) return;
        
        bucket(key).remove(key);
        count--;
    }
};
