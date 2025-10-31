#include <iostream>
#include <string>    

using namespace std;


struct MyArr {
    char* data;   //указатель на динамический массив 
    int size;     
    int capacity; 
};

//инициализация массива
void initArray(MyArr &arr) {
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}

//освобождение памяти
void freeArr(MyArr &arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}



//проверка и расширение памяти при необходимости (внутренняя функция)
void ensureCapacity(MyArr &arr, int newSize) {
    if (newSize <= arr.capacity) return;

    int newCapacity = arr.capacity == 0 ? 1 : arr.capacity;
    while (newCapacity < newSize)
        newCapacity *= 2;

    char* newData = new char[newCapacity]; // Адаптировано для char
    for (int i = 0; i < arr.size; ++i)
        newData[i] = arr.data[i];

    delete[] arr.data;
    arr.data = newData;
    arr.capacity = newCapacity;
}

// добавление в конец
void addEnd(MyArr &arr, char val) { // Адаптировано для char
    ensureCapacity(arr, arr.size + 1);
    arr.data[arr.size++] = val;
}

//удаление по индексу
void delAt(MyArr &arr, int idx) {
    if (idx < 0 || idx >= arr.size) {
       
        return;
    }

    //сдвигаем элементы
    for (int i = idx; i < arr.size - 1; ++i)
        arr.data[i] = arr.data[i + 1];

    arr.size--;

    //уменьшаем capacity, если слишком много пустого места
    if (arr.size * 4 <= arr.capacity && arr.capacity > 1) {
        int newCapacity = arr.capacity / 2;
        char* newData = new char[newCapacity]; // Адаптировано для char
        for (int i = 0; i < arr.size; ++i)
            newData[i] = arr.data[i];
        delete[] arr.data;
        arr.data = newData;
        arr.capacity = newCapacity;
    }
}

void arr_pop_back(MyArr &arr) {
    if (arr.size > 0) {
        
        delAt(arr, arr.size - 1);
    }
}


void arr_sort(MyArr& arr) {
    if (arr.size < 2) {
        return;
    }

    int len = arr.size;
    for (int i = 0; i < len; ++i) {
        for (int j = 0; j < len - 1 - i; ++j) {
            // Сравниваем элементы массива
            if (arr.data[j] > arr.data[j + 1]) {
                // Меняем местами
                char temp = arr.data[j];
                arr.data[j] = arr.data[j + 1];
                arr.data[j + 1] = temp;
            }
        }
    }
}

void arr_print(const MyArr& arr) {
    bool first_char = true;
    for (int i = 0; i < arr.size; ++i) {
        if (!first_char) {
            cout << ", ";
        }
        cout << arr.data[i];
        first_char = false;
    }
}

void findSubsetsRecursive(MyArr& input_arr,       
                          int start_index,        
                          MyArr& curr_subset_arr, 
                          bool& is_first_print)   
{
    if (!is_first_print) {
        cout << ", ";
    }

    cout << "{ ";
    arr_print(curr_subset_arr); // Используем arr_print
    cout << " }";
    is_first_print = false; 

    for (int i = start_index; i < input_arr.size; ++i) {
        

        if (i > start_index && input_arr.data[i] == input_arr.data[i - 1]) {
            continue;
        }

        // Добавляем элемент в текущее подмножество
        addEnd(curr_subset_arr, input_arr.data[i]);
        
        // Уходим в рекурсию для следующего элемента
        findSubsetsRecursive(input_arr, i + 1, curr_subset_arr, is_first_print);
        
        // Убираем элемент 
        arr_pop_back(curr_subset_arr);
    }
}


void generateAllSubsets(MyArr& input_arr) {
    //cортируем исходный массив
    arr_sort(input_arr);

    MyArr current_subset_arr;
    initArray(current_subset_arr); // Инициализируем массив для текущего подмножества
    
    bool is_first_print = true; 

    findSubsetsRecursive(input_arr, 0, current_subset_arr, is_first_print);

    freeArr(current_subset_arr); // Очищаем память
}

int main() {
    
    string input_line;

    cout << "Введите строку элементов без пробелов (например, xyz или 121): ";
    getline(cin, input_line);

    MyArr input_arr;
    initArray(input_arr);
    for (char character : input_line) {
        addEnd(input_arr, character); 
    }

    cout << "\nИсходная строка: " << input_line << "" << endl << endl;

    cout << "Результат:" << endl;
    cout << "[ ";
    generateAllSubsets(input_arr); 
    cout << " ]" << endl;

    freeArr(input_arr); 
    return 0;
}