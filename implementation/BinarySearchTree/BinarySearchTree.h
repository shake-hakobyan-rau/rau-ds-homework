#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H
#include <iostream>

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };
    
    Node* _root;
    int _size;
    
    Node* insert_recursive(Node* node, const T& value){
        if(node == nullptr){
            _size++;
            return new Node(value);
        }
        if(value < node->data){
            node->left = insert_recursive(node->left, value);
        }
        else if(value > node->data){
         node->right = insert_recursive(node->right, value);
        }
        return node;    
        
    }
    Node* find_min(Node* node) const{
        while(node != nullptr && node->left != nullptr){
            node = node->left;
        }
        return node;
    }
    Node* remove_recursive(Node* node, const T& value){
    if(node == nullptr){
            return nullptr;//?
        }
        if(value < node->data){
            node->left = remove_recursive(node->left, value);
        }
        else if(value > node->data){
        node->right = remove_recursive(node->right, value);    
        }
        else{
         if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                _size--;
                return temp;
            }

            // Нет правого потомка
            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                _size--;
                return temp;
            }

            // Есть оба потомка
            Node* temp = find_min(node->right);
            node->data = temp->data;
            node->right = remove_recursive(node->right, temp->data);
        }

        return node;
    }    
            
    
    
    Node* find_recursive(Node* node, const T& value) const {
        if (node == nullptr || node->data == value) {
            return node;
        }

        if (value < node->data) {
            return find_recursive(node->left, value);
        }

        return find_recursive(node->right, value);
    }

    void clear_recursive(Node* node){
        if(node == nullptr){
            return;
        }
       clear_recursive(node->left);
       clear_recursive(node->right);
       delete node;
    }
    int height_recursive(Node* node) const{
        if(node == nullptr){
            return -1;
        }
        int left_h = height_recursive(node->left);
        int right_h = height_recursive(node->right);
        return 1 + (left_h > right_h ? left_h : right_h);
    }

public:
    /// 1. Конструктор по умолчанию
    BinarySearchTree() : _root(nullptr), _size(0){}

    
    
    /// 2. Деструктор
    ~BinarySearchTree(){
     clear_recursive(_root);
     _root = nullptr;
     _size = 0;   
    }
    
    /// 3. Конструктор копирования
    BinarySearchTree(const BinarySearchTree& other): _root(nullptr), _size(other._size){
        auto copy = [](auto& self, Node* node) -> Node* {
            if(node == nullptr){
                return nullptr;
            }
            Node* newNode = new Node(node->data);
            newNode->left = self(self, node->left);
            newNode->right = self(self, node->right);
            return newNode;
        };
        _root = copy(copy, other._root);
    }
    
    
    BinarySearchTree& operator=(const BinarySearchTree& other){
        if(this == &other){
            return *this;
        }
        clear_recursive(_root);
    
    auto copy = [](auto& self, Node* node) -> Node* {
            if(node == nullptr){
                return nullptr;
            }
            Node* newNode = new Node(node->data);
            newNode->left = self(self, node->left);
            newNode->right = self(self, node->right);
        };
        _root = copy(copy, other._root);
        _size = other._size;
        return *this;
        }
    /// 5. insert(const T& value) - вставить
    void insert(const T& value){
        _root = insert_recursive(_root, value);
    }
    
    /// 6. remove(const T& value) - удалить
    void remove(const T& value){
         
        _root = remove_recursive(_root, value);
    }
    
    
    /// 7. find(const T& value) - найти элемент
    bool find(const T& value) const{
       return find_recursive(_root, value) != nullptr;
    }
    /// 8. inorder() - обход в порядке (выводит на консоль)
    void inorder() const{
    auto walk = [](auto& self, Node* node) -> void{
        if(node == nullptr){
            return;
        }
        self(self, node->left);
        std::cout << node->data << " ";
        self(self, node->right);
     };   
      walk(walk, _root);
      std::cout << std::endl;
    }    
     
    
    
    /// 9. preorder() - префиксный обход
    void preorder() const{
    auto walk = [](auto& self, Node* node) -> void{
    if(node == nullptr){
            return;
        }
        std::cout <<  node->data << " ";
        self(self, node->left);
        self(self, node->right);
        }; 
        walk(walk, _root);
      std::cout << std::endl;
          
    }
    
    /// 10. postorder() - постфиксный обход
    void postorder() const{
     auto walk = [](auto& self, Node* node) -> void{
    if(node == nullptr){
            return;
        }
    self(self, node->left);
        self(self, node->right);
         std::cout <<  node->data << " ";
    };
     walk(walk, _root);
      std::cout << std::endl;
     }   
    /// 11. size() - количество элементов
    int size() const{
     auto count = [](auto& self, Node* node) -> int{
    if(node == nullptr){
            return 0;
        }
        return 1 + self(self, node->left) + self(self, node->right);
    };
    return count(count, _root);
}
    /// 12. height() -} высота дерева
    int height() const{
    auto get_height = [](auto& self, Node* node) -> int{
        if(node == nullptr){
            return -1;
        }  
        int left_h = self(self, node->left);
        int right_h = selt(self, node->right);
        return 1 + (left_h > right_h ? left_h : right_h); 
        };
        return get_height(get_height, _root);
    }
    
    /// 13. clear() - очистить
    void clear(){
    auto destroy = [](auto& self, Node* node) -> void{
     if(node == nullptr){
            return;
        }
     
        self(self, node->left);
        self(self, node->right);
        delete node;
    };
    destroy(destroy, _root);
    _root = nullptr;
    }       
    /// 14. is_empty() - пусто ли
    bool is_empty() const{
        return _root == nullptr;
    }    
    
};

#endif // BINARYSEARCHTREE_H
