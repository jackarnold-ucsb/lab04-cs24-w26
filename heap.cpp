// heap.cpp
// Diba Mirza

#include "heap.h"
#include <iostream>
using std::cout;

// Builds a heap from the range [start, end) using the heapify algorithm
// Should run in O(n) time
Heap::Heap(std::vector<int>::iterator start, std::vector<int>::iterator end){
    // copy the input range into our internal vector
    vdata.assign(start, end);
    // heapify: perform sift-down starting from the last non-leaf node
    if(!vdata.empty()){
        int n = static_cast<int>(vdata.size());
        for(int i = (n/2) - 1; i >= 0; --i){
            // sift down from i
            int idx = i;
            while(true){
                int left = 2*idx + 1;
                if(left >= n) break;
                int right = left + 1;
                int smallest = idx;
                if(vdata[left] < vdata[smallest]) smallest = left;
                if(right < n && vdata[right] < vdata[smallest]) smallest = right;
                if(smallest == idx) break;
                std::swap(vdata[idx], vdata[smallest]);
                idx = smallest;
            }
        }
    }
}

// Pushes a value into the heap, then ensures
// the heap is correctly arranged
void Heap::push(int value){
    // append at end and sift up
    vdata.push_back(value);
    int idx = static_cast<int>(vdata.size()) - 1;
    while(idx > 0){
        int parent = (idx - 1) / 2;
        if(vdata[idx] < vdata[parent]){
            std::swap(vdata[idx], vdata[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

// Pops the minimum value off the heap
// (but does not return it), then ensures
// the heap is correctly arranged
void Heap::pop(){
    if(vdata.empty()) return;
    int n = static_cast<int>(vdata.size());
    // move last element to root and pop
    vdata[0] = vdata.back();
    vdata.pop_back();
    n--;
    // sift-down from root
    int idx = 0;
    while(true){
        int left = 2*idx + 1;
        if(left >= n) break;
        int right = left + 1;
        int smallest = idx;
        if(vdata[left] < vdata[smallest]) smallest = left;
        if(right < n && vdata[right] < vdata[smallest]) smallest = right;
        if(smallest == idx) break;
        std::swap(vdata[idx], vdata[smallest]);
        idx = smallest;
    }
}

// Returns the minimum element in the heap
int Heap::top(){
  if(vdata.empty()){
      // undefined behaviour; mimic std::priority_queue
      throw std::out_of_range("heap is empty");
  }
  return vdata[0];
}

// Returns true if the heap is empty, false otherwise
bool Heap::empty(){
  return vdata.empty();
}
    