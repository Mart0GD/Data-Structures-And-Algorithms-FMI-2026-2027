#pragma once

#ifndef __BINARY_HEAP_HPP_INCLUDED__
#define __BINARY_HEAP_HPP_INCLUDED__

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace sdp
{

template <typename T>
class BinaryHeap {
    template <typename U> friend void heapSort(U* data, size_t size);

public:
    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }

    const T& top() const
    {
        assert("Heap empty!" && !empty());
        return data[0];
    }

    T pop()
    {
        assert("Heap empty!" && !empty());

        T res = std::move(data[0]);
        if (size() > 1) {
            data[0] = std::move(data.back());
            sift_down(data.data(), size() - 1, 0);
        }

        data.pop_back();
        return res;
    }

    void push(const T& what)
    {
        data.push_back(what);
        sift_up(data.data(), size() - 1);
    }

private:

    static size_t parent(size_t index)
    {
        return index > 0 ? (index - 1) / 2 : 0;
    }

    static size_t first_child(size_t index, size_t size)
    {
        return index * 2 + 1 < size ? index * 2 + 1 : size;
    }

    static void sift_up(T* data, size_t index)
    {
        size_t p = parent(index);
        T val = std::move(data[index]);

        // Insertion sort upwards
        while (index > 0 && data[p] > val) {
            data[index] = std::move(data[p]);
            index = p;
            p = parent(index);
        }

        data[index] = std::move(val);
    }

    static void sift_down(T* data, size_t size, size_t index)
    {
        size_t ch = first_child(index, size);
        T val = std::move(data[index]);

        while (ch < size) {

            // Choose the smallest child
            if (ch < size - 1 && data[ch] > data[ch + 1]) ch++;

            if (data[ch] < val) {
                data[index] = std::move(data[ch]);
                index = ch;
                ch = first_child(index, size);
            }
            else break;
        }

        data[index] = std::move(val);
    }

private:
    std::vector<T> data;
};

template <typename T>
inline void heapSort(T* data, size_t size)
{
    // Heapify -> we make the array a (min) heap
    for (int pos = (int)size / 2 - 1; pos >= 0; --pos) {
        BinaryHeap<T>::sift_down(data, size, pos);
    }

    // At each cycle the last element is the current smallest
    for (int pos = (int)size - 1; pos > 0; --pos) {
        std::swap(data[0], data[pos]);
        BinaryHeap<T>::sift_down(data, pos, 0);
    }

    // The array is in descending order, so we reverse it
    for (int head = 0, tail = (int)size - 1; head < tail; ++head, --tail)
        std::swap(data[head], data[tail]);
}

}

#endif // __BINARY_HEAP_HPP_INCLUDED__
