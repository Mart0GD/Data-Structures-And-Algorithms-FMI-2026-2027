#include <vector>
using namespace std;

class OpenSet
{
    enum State { EMPTY, FULL, DELETED };

    vector<int> keys;
    vector<State> state;
    int count = 0;   // real 
    int used = 0;    // real + tombstones

    int find(int key) {
        int pos = (unsigned)key % keys.size();
        
        while (state[pos] != EMPTY) {
            if (state[pos] == FULL && keys[pos] == key) return pos;
            pos = (pos + 1) % keys.size();
        }
        
        return -1;
    }

    void place(int key) {
        int pos = (unsigned)key % keys.size();
        while (state[pos] == FULL) pos = (pos + 1) % keys.size();

        if (state[pos] == EMPTY) used++;
        
        keys[pos] = key;
        state[pos] = FULL;
        count++;
    }

    void rehash(int newSize)
    {
        vector<int> oldKeys(newSize);
        vector<State> oldState(newSize, EMPTY);
        
        swap(oldKeys, keys);
        swap(oldState, state);
        count = used = 0;
        
        for (int i = 0; i < (int)oldKeys.size(); i++)
            if (oldState[i] == FULL) place(oldKeys[i]);
    }

public:
    OpenSet() : keys(7), state(7, EMPTY) {}

    bool contains(int key) { return find(key) != -1; }

    void insert(int key) {
        if (contains(key)) return;
        if (used + 1 > 0.75 * keys.size())  // load factor >= 0.75
            rehash(2 * count + 3);
        place(key);
    }

    void erase(int key) {
        int pos = find(key);
        if (pos == -1) return;
        
        state[pos] = DELETED; // don't touch used
        count--;
    }
};
