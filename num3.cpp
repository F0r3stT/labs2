#include <iostream>
#include <string>

using namespace std;

struct InArr
{
    int* data; //указатель на динамический массив элементов
    int size;
    int capac;
};

//инициализация массива
void initArr(InArr& arr, int inCapac=4)
{
    if(inCapac <=0)
        inCapac = 4;

    arr.data=new int[inCapac];
    arr.size = 0;
    arr.capac = inCapac;
}

//освобождения памяти
void freeArr(InArr& arr)
{
    delete[] arr.data;
    arr.data = nullptr;
    arr.size = 0;

}

//увеличение ёмкости массива
void resizeArr(InArr& arr) {
    int newCapac = (arr.capac == 0) ? 4 : arr.capac * 2;
    int* newData = new int[newCapac]; //создаём большой массив
    for (int i = 0; i < arr.size; i++) {
        newData[i] = arr.data[i];
    }
    delete[] arr.data;
    arr.data = newData;
    arr.capac = newCapac;
}

//добавляет элемент в конец (поведение списка/мультимножества)
void pushBackArr(InArr& arr, int value) {
    if (arr.size >= arr.capac) {
        resizeArr(arr);
    }
    arr.data[arr.size++] = value;
}

//удаляет элемент с конца
void popBackArr(InArr& arr)
{
    if(arr.size>0)
    {
        arr.size--;
    }
}

//копия массива
void copyArr(InArr& dest, const InArr& src)
{
    dest.data = new int[src.capac];
    dest.size = src.size;
    dest.capac = src.capac;
    for(int i=0; i<src.size; i++)
    {
        dest.data[i] = src.data[i];
    }
}

void initSet(InArr& set, int inCap = 4) {
    initArr(set, inCap);
}


void freeSet(InArr& set) {
    freeArr(set);
}



//вставляет элемент в множество, сохраняя его отсортированным и уникальным
void insertSet(InArr& set, int value) {
    int pos = 0;
    while (pos < set.size && set.data[pos] < value) {
        pos++;
    }

    if (pos < set.size && set.data[pos] == value) {
        return; //элемент уже существует
    }

    if (set.size >= set.capac) {
        resizeArr(set);
    }

    for (int i = set.size; i > pos; i--) {
        set.data[i] = set.data[i - 1];
    }

    set.data[pos] = value;
    set.size++;
}

//двумерный динамический массив
struct InDoubleArr
{
    InArr* data;
    int size;
    int capac;
};


void initDoubleArr(InDoubleArr& arr, int c) {
    arr.capac = c;
    arr.size = c;
    arr.data = new InArr[c];
    for (int i = 0; i < c; i++) {
        initArr(arr.data[i]); 
    }
}

//освобождение памяти двойного массива
void freeDoubleArr(InDoubleArr& arr)
{
    for(int i=0; i< arr.size; i++)
    {
        freeArr(arr.data[i]);
    }
    delete[] arr.data;
    arr.data = nullptr;
    arr.size =0;
    arr.capac =0;
}


//функция для обмену двух целочиленных знач
void mySwap(int& a, int& b)
{
    int tmp=a;
    a=b;
    b=tmp;
}

//сортировка пузырьковая (для эффективности рекурсии)
void mySort(InArr& vec, bool desc)
{
    if(vec.size < 2)
        return;
    for(int i=0; i<vec.size -1 ; i++)
    {
        for(int j=0; j<vec.size -i -1; j++)
        {
            bool swopped = false; //сортировка идёт по убыванию
            if(desc)
            {
                if(vec.data[j] < vec.data[j+1])
                {
                    swopped = true;
                }
            }
            else
            {
                if(vec.data[j] > vec.data[j+1])
                {
                    swopped = true;
                }
            }
            if(swopped)
            {
                mySwap(vec.data[j], vec.data[j+1]);
            }
        }
    }
}

void printSubsets(InDoubleArr& subsets, int targetSum) {
    cout << "Сумма каждого подмножества: " << targetSum << endl;
    
    for (int i = 0; i < subsets.size; ++i) {
        cout << "  Подмножество " << (i + 1) << ": { ";
         InArr& subset = subsets.data[i];
        
        for (int j = 0; j < subset.size; ++j) {
            cout << subset.data[j];
            if (j < subset.size - 1) {
                cout << ", ";
            }
        }
        cout << " }" << endl;
    }
}


//рекурсивная функция для разбиения множества на подмножества с равной суммой
bool canPartRec(const InArr& nums, int idx, InArr& subsSum, InDoubleArr& resSubs, int targetSum)
{
    //все числа успешно размещены
    if (idx == nums.size) {
        return true;
    }
    
    int currNum = nums.data[idx]; //число для размещения

    //пытаемся положить число в каждое из 'k' подмножеств
    for (int i = 0; i < resSubs.size; ++i) {
    
        //если предыдущее подмножество имело ту же сумму,
        // нет смысла пробовать класть в это (т.к. они взаимозаменяемы)
        if (i > 0 && subsSum.data[i] == subsSum.data[i - 1]) {
            continue;
        }

        //проверяем, влезает ли число в подмножество
        if (subsSum.data[i] + currNum <= targetSum)
        {
            subsSum.data[i] += currNum; 
            pushBackArr(resSubs.data[i], currNum); // Кладем число

            //рекурсивно пытаемся разместить следующее число 
            if (canPartRec(nums, idx + 1, subsSum, resSubs, targetSum)) {
                return true; 
            }

            //если рекурсивный вызов не удался, отменяем действие
            popBackArr(resSubs.data[i]); //забираем число обратно
            subsSum.data[i] -= currNum; //восстанавливаем сумму
        }
    }
    
    //если перепробовали все k подмножеств, и никуда не влезло
    return false;
}


//парсинг ввода
bool parseInput(const string& inputLine, InArr& numbers) {
    string currentToken;
    for (char character : inputLine) {
        if (character == ' ') { 
            if (!currentToken.empty()) { 
                int val;
                size_t pos; 
                
                try {
                    val = stoi(currentToken, &pos); //преобразователь текста в числа
                    if (pos != currentToken.length()) {
                        cout << "Ошибка. Некорректный ввод. " << currentToken << " содержит нечисловые символы." << endl;
                        return false;
                    }
                    if (val <= 0) {
                        cout << "Ошибка. Некорректный ввод " << currentToken << " не является натуральным числом." << endl;
                        return false;
                    }
                } 
                catch (invalid_argument& e) {
                    cout << "Ошибка: Некорректный ввод. '" << currentToken << "' не является числом." << endl;
                    return false;
                } 
                catch (out_of_range& e) {
                    cout << "Ошибка: Введенное число '" << currentToken << "' слишком велико." << endl;
                    return false;
                }
                
                //добавляем число в массив
                pushBackArr(numbers, val);
                currentToken = "";
            }
        } else {
            currentToken += character;
        }
    }
    
    //обработка последнего числа
    if (!currentToken.empty()) {
        int value;
        size_t pos;
        
        try {
            value = stoi(currentToken, &pos);
            if (pos != currentToken.length()) {
                cout << "Ошибка. Некорректный ввод. " << currentToken << " содержит нечисловые символы." << endl;
                return false;
            }
            if (value <= 0) {
                cout << "Ошибка. Некорректный ввод. " << currentToken << " не является натуральным числом." << endl;
                return false;
            }
        } 
        catch (invalid_argument& e) {
            cout << "Ошибка: Некорректный ввод. '" << currentToken << "' не является числом." << endl;
            return false;
        } 
        catch (out_of_range& e) {
            cout << "Ошибка: Введенное число '" << currentToken << "' слишком велико." << endl;
            return false;
        }
        
        //используем pushBackArr, чтобы создать МУЛЬТИМНОЖЕСТВО
        pushBackArr(numbers, value);
    }
    return true;
}

int main() {

    cout << "Введите множество натуральных чисел через пробел (например, 4 10 5 1 3 7):" << endl;
    string inputLine;
    getline(cin, inputLine);

    InArr numbers;
    initArr(numbers); 
    if (!parseInput(inputLine, numbers)) {
        freeArr(numbers);
        return 1;
    }

    if (numbers.size == 0) {
        cout << "Ошибка: Введено пустое множество." << endl;
        freeArr(numbers);
        return 1;
    }

    //Считаем общую сумму
    long totalSum = 0;
    for (int i = 0; i < numbers.size; ++i) {
        totalSum += numbers.data[i];
    }

    //множество для храненич делителей
    InArr divisors;
    initSet(divisors); 

    for (int i = 1; i * i <= totalSum; ++i) {
        if (totalSum % i == 0) {
            insertSet(divisors, i); 
            if (i * i != totalSum) {
                insertSet(divisors, totalSum / i); 
            }
        }
    }
    

    bool anySolutionFound = false; //флаг для проверка что нашли хотя б 1 решение

    //копия мультимножества для сортировки
    InArr sortedNumbers;
    copyArr(sortedNumbers, numbers);
    //сортировка (это важно для эффективности рекурсии)
    mySort(sortedNumbers, true); 

    //перебираем все возможные суммы (каждый делитель)
    for (int k = 0; k < divisors.size; ++k) {
        int targetSum = divisors.data[k];
        
        // Сумма всего множества не является решением (это 1 подмножество)
        if (targetSum >= totalSum) continue; 

        // Проверяем, есть ли число, которое больш целевой суммы
        if (sortedNumbers.data[0] > targetSum) {
             continue; 
        }

        int numSubsets = totalSum / targetSum; //кол-во подмножеств
        
        //Готовим структуры для рекурсии
        InDoubleArr resultSubsets;
        InArr subsetSums;
        initDoubleArr(resultSubsets, numSubsets);
        initArr(subsetSums, numSubsets);
        //Инициализируем массив сумм нулями
        for(int i = 0; i < numSubsets; ++i) {
            pushBackArr(subsetSums, 0);
        }

        //Запускаем рекурсивный поиск
        if (canPartRec(sortedNumbers, 0, subsetSums, resultSubsets, targetSum)) {
            printSubsets(resultSubsets, targetSum);
            anySolutionFound = true;
        }
        
        //Очищаем память перед следующей итерацией цикла
        freeDoubleArr(resultSubsets);
        freeArr(subsetSums);
    }

    if (!anySolutionFound) {
        cout << "Невозможно разбить данное множество на подмножества с равной суммой." << endl;
    }


    return 0;
}