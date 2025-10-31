#include <iostream>

using namespace std;


const int MAX_SIZE = 100;

struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int val) : value(val), left(nullptr), right(nullptr) {}
};


struct SimpleArray {
    int* arr;      //указатель на массив
    int size;      
    int capacity;  
};


void initArray(SimpleArray& treeArray, int cap = MAX_SIZE) {
    //выделяем память под массив
    treeArray.arr = new int[cap];
    treeArray.size = 0;
    treeArray.capacity = cap;
}


void destroyArray(SimpleArray& treeArray) {
    delete[] treeArray.arr;
    treeArray.arr = nullptr;
    treeArray.size = 0;
    treeArray.capacity = 0;
}


bool addToArray(SimpleArray& treeArray, int val) {
    //проверка на выход за пределы выделенной памяти
    if (treeArray.size >= treeArray.capacity) {
        cerr << "Ошибка: Достигнута максимальная емкость массива ("
             << treeArray.capacity << "). Ввод остановлен." << endl;
        return false;
    }
    treeArray.arr[treeArray.size] = val;
    treeArray.size++;
    return true;
}


int* begin(const SimpleArray& treeArray) {
    return treeArray.arr;
}

int* end(const SimpleArray& treeArray) {
    return treeArray.arr + treeArray.size;
}


void insertNode(Node*& root, int val) {
    if (root == nullptr) {
        root = new Node(val);
        return;
    }

    //рекурсивно идем влево, если значение меньше
    if (val < root->value) {
        insertNode(root->left, val);
    }
    //рекурсивно идем вправо, если значение больше
    else if (val > root->value) {
        insertNode(root->right, val);
    }
}


int my_max(int val_a, int val_b) {
    return (val_a > val_b) ? val_a : val_b;
}


int findHeight(Node* root) {
    if (root == nullptr) {
        return -1;
    }

    //находим высоту левого и правого поддереьев
    int leftHeight = findHeight(root->left);
    int rightHeight = findHeight(root->right);

    return 1 + my_max(leftHeight, rightHeight);
}


void deleteTree(Node*& root) {
    if (root == nullptr) {
        return;
    }

    
    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
    root = nullptr;
}

int main() {
    Node* rootNode = nullptr;
    
    SimpleArray numbersArray;
    initArray(numbersArray, MAX_SIZE);

    cout << "Введите числа, разделенные пробелом: ";
    
    int currentNum;
    bool readError = false;

    while (cin >> currentNum) {
        
        if (!addToArray(numbersArray, currentNum)) {
            //если массив переполнен, прекращаем чтение
            break;
        }

       
        if (cin.peek() == '\n') {
            break;
        }
    }

    if (cin.fail() && !cin.eof()) {
        readError = true;
        cerr << "Ошибка. Встречен нечисловой ввод. Обработка остановлена." << endl;
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n');
    }

    if (numbersArray.size == 0) {
        cout << "Ввод пуст или не содержит чисел. Высота дерева: -1" << endl;
        destroyArray(numbersArray);
        return 0;
    }

    for (int num : numbersArray) {
        insertNode(rootNode, num);
    }

    //вычисляем высоту
    int treeHeight = findHeight(rootNode);

    cout << "Высота дерева: " << treeHeight << endl;


    return 0;
}