#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>
#include <algorithm>
template <typename T>
class MaxHeap{
    std::vector<T> heap;
    
    size_t parent (size_t i) const {
        return (i - 1) / 2;
    }
    
    size_t leftChild(size_t i) const {
        return 2 * i + 1;
    }
    
    size_t rightChild(size_t i) const {
        return 2 * i + 2;
    }     
    
    void siftUp(size_t i) {
        while(i > 0 && heap[i] > heap[parent(i)]){
            std::swap(heap[i],heap[parent(i)]);
            i = parent(i);
        }
    }
    
    void siftDown(size_t i) {
        size_t large = i;
        size_t left = leftChild(i);
        size_t right = rightChild(i);
        
        if(left < heap.size() && heap[left] > heap[large]){
            large = left;
        }
        if(right < heap.size() && heap[right] > heap[large]) {
            large = right;
        }
        if(large != i){
            std::swap(heap[i], heap[large]);
            siftDown(large);
        }
    }
    public:
    MaxHeap() {}
    
    MaxHeap(const std::vector<T>& data){
        heap = data;
        if(heap.size() <= 1) return;
        
        for(int i = static_cast<int>(heap.size() / 2) - 1; i >= 0; --i){
            siftDown(i);
        }
    }
    
    void push(const T& value){
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }
    
    void pop(){
        if(heap.empty()) return;
        
        heap[0] = heap.back();
        heap.pop_back();
        
        if(!heap.empty()){
            siftDown(0);
        }
    }
    
    const T& top() const {
        if(heap.empty()) throw std::runtime_error("heap is empty");
        return heap[0];
    }
    
    size_t size() const {
        return heap.size();
        }
    
    bool empty () const {
        return heap.empty();
    }
    
    void clear() {
        heap.clear();
    }
    
    static bool isHeap(const std::vector<T>& data){
        size_t n = data.size();
        if(n <= 1) return true;
        
        for(size_t i = 0; i <= (n / 2) - 1; ++i){
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;
            
            if(left < n && data[i] < data[left]) return false;
            if(right < n && data[i] < data[right]) return false;
        }
        return true;
    }
    
    void print(){
        for(const auto& val : heap){
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }
};
int main()
{
MaxHeap<int> h1;
h1.push(10);
h1.push(30);
h1.push(20);
assert(h1.top() == 30);
h1.pop();
assert(h1.top() == 20);
std::cout << "Тест 1 пройден" << std::endl;

std::vector<int> data = {4, 10, 3, 5, 1};
MaxHeap<int> h2(data);
assert(h2.top() == 10);
std::cout << "Куча: ";
h2.print();

std::vector<int> validHeap = {50, 30, 20, 10, 5};
std::vector<int> invalidHeap = {10, 30, 20, 50, 5};

assert(MaxHeap<int>::isHeap(validHeap) == true);
assert(MaxHeap<int>::isHeap(invalidHeap) == false);
std::cout << "Тест isHeap пройден" << std::endl;

assert(!h1.empty());
h1.clear();
assert(h1.empty() && h1.size() == 0);
std::cout << "Тест пройден" << std::endl;

return 0;
}
