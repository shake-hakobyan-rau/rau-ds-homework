#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>

template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;
    
    // Вспомогательные методы для навигации
    size_t parent(size_t i) const{
        return (i - 1) / 2;
    }
    size_t leftChild(size_t i) const{
        return 2 * i + 1;
    }
    size_t rightChild(size_t i) const{
        return 2 * i + 2;
    }
    
    // Внутренние методы для поддержания свойства кучи
    void siftUp(size_t i){
        while(i > 0 && heap[parent(i)] < heap[i]){
            std::swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }
    void siftDown(size_t i){
        size_t maxIndex = i;
        size_t l = leftChild(i);
        size_t r = rightChild(i);
    
if(l < heap.size() && heap[l] > heap[maxIndex]){
    maxIndex = l;
}
if(r < heap.size() && heap[r] > heap[maxIndex]){
    maxIndex = r;
}
if(i != maxIndex){
    std::swap(heap[i], heap[maxIndex]);
    siftDown(maxIndex);
}
}
public:
    // Конструкторы
    MaxHeap() = default;
        
    
    MaxHeap(const std::vector<T>& data): heap(data){
    if(heap.empty()) return;
    for(int i = static_cast<int>(heap.size() / 2) - 1; i >= 0; --i){
        siftDown(static_cast<size_t>(i));
    }
}
 //Основные операции
    void push(const T& value){
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }
    void pop(){
        if(empty()){

        
        throw std::out_of_range("Heap is empty");
    }
        heap[0] = heap.back();
        heap.pop_back();
        if(!empty()){

        siftDown(0);
        }
    }
    const T& top() const{
        if(empty()){
        throw std::out_of_range("Heap is empty");
    }
    return heap[0];
    }
    // Вспомогательные операции
    size_t size() const{
        return heap.size();
    }

    bool empty() const{
        return heap.empty();
        
    }
    void clear(){
        heap.clear();

        }
    
    
    // Дополнительный метод
    static bool isHeap(const std::vector<T>& data){
        size_t n = data.size();
        for(size_t i = 0; i < n / 2; ++i){
            size_t l = 2 * i + 1;
            size_t r = 2 * i + 2;
            if(l < n && data[i] < data[l]) return false; 
            if(r < n && data[i] < data[r]) return false;                 

         }   
        return true;
    }
};

int main(){
MaxHeap<int> heap;
heap.push(5);
heap.push(10);
std::cout << heap.top() << std::endl;//10
std::cout << heap.size() << std::endl;//2
std::cout << heap.empty() << std::endl;//0
heap.clear();
std::cout << "Empty after clear: " << heap.empty() << std::endl;//1

heap.push(10);
heap.push(30);
heap.push(20);
heap.pop();
std::cout << heap.top() << std::endl;//20
std::vector<int> data = {4, 10, 3, 5, 1};
MaxHeap<int> builtHeap(data);
std::cout << builtHeap.top() <<std::endl;//10
std::vector<int> validHeap = {50, 30, 20, 10, 5};
std::vector<int> invalidHeap = {10, 30, 20, 5, 50};

bool result1 = MaxHeap<int>::isHeap(validHeap);    // true
bool result2 = MaxHeap<int>::isHeap(invalidHeap);  // false
return 0;
}
