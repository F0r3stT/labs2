#include <iostream>
#include <fstream>
#include <string>

using namespace std;
const int HASH_TABLE = 1009;
struct Node{
    string val;
    Node* next;
};

//структура хэш-таблиц для управления множествами
struct CustomHash
{
    Node** buckets;
    int tableSize;
};

//хэш-функция, которая превращает строку в большое положительное число
long hashFunc(const string& str)
{
    long hash = 5381;
    for(char chr : str)
    {
//сдвигаем бит влево на 5 (то же самое что и умножить на 2^5)
        hash = ((hash << 5) + hash) +chr; //к результату прибавть ASCII-код символа chr
    } 
    return hash;
}

//выделение памяти под хэш-таблицу
void initializeSet(CustomHash& set)
{
    //установка размера
    set.tableSize = HASH_TABLE;
    //выделяем память для массива из tableSize
    set.buckets = new Node*[set.tableSize]; //выделяем память для массива указателей
    for(int i=0; i< set.tableSize; i++)
    {
        //изначально все корзины пустые
        set.buckets[i] = NULL;
    }
}

//функция оссвобождения памяти выделенную под хэш-таблицу
void freeSet(CustomHash& set)
{
    for(int i=0; i< set.tableSize; i++)
    {
    //проходим по каждой карзине и берём начало списка в корзине
        Node* currNode = set.buckets[i];
        //проходим по всему связному списку в этой корзине
        while(currNode != NULL)
        {
            Node* toDel = currNode; 
            currNode = currNode->next;

            delete toDel; //удаляем запомненный узел
        }
    }
    delete[] set.buckets;
}

//проверка наличия элемента
bool checkElem(const CustomHash& set, const string& elem)
{
    //вычисление хэш для элемента
    unsigned long hash = hashFunc(elem);
    //вычисление индекса корзины 
    int idx = hash % set.tableSize;

    Node* currNode = set.buckets[idx]; //получаем указатель на начало списка в этой корзине
//проходим по списку
    while (currNode != NULL)
    {
    //соавниваем значение в узле с искомым элементом
        if(currNode ->val == elem)
        {
            return true;
        }
        currNode = currNode ->next;//к след узлу
    }
    return false;
}

void addElem(CustomHash& set, const string& elem)
{
    if(checkElem(set, elem))
    {
        cout << "Элемент " << elem << " уже существует в множестве" << endl;
        return;
    }

    //если элемента нет, то вычисляем его хэш и индекс корзины
    unsigned long hash = hashFunc(elem);
    int idx = hash % set.tableSize;

    Node* newNode = new Node;

    newNode->val = elem;

    newNode->next = set.buckets[idx]; //новый узел указывает на бывший первый
    set.buckets[idx] = newNode; //корзина указывает на новый узел

    cout << "Элемент " << elem << " успешно добавлен" << endl;
}

//удаляет элемент из множества set
void removeElem(CustomHash& set, const string& elem)
{
    unsigned long hash = hashFunc(elem);
    int idx = hash % set.tableSize;

    Node* currNode = set.buckets[idx];
    Node* prevNode = NULL;

    while (currNode != NULL)
    {
        if(currNode->val == elem)
        {
            if(prevNode == NULL) //если нашли элемент
            {
                set.buckets[idx] = currNode->next; //указатель на следующий узел
            }
            else {
                //если в середине или конце, то связываем предыдущий со следующим
                prevNode ->next = currNode->next;
            }

            //освобождаем паммять
            delete currNode;
            cout << "Элемент " << elem << " успешно удален" << endl;
            return;
        }
        //если не нашли двигаемся дальше
        prevNode = currNode;
        currNode = currNode->next;
    }
    cout << "Элемент " << elem << " не найден в множестве " << endl;
}

bool loadFromFile(CustomHash& set, const string& fPath)
{
    ifstream inFile(fPath);
    if(!inFile.is_open())
    {
        cout << "Ошибка не удалось открыть файл" << fPath << endl;
        return false;
    }
    cout << "Загрузка данных из файла" << endl;
    string currLine;

    while(getline(inFile, currLine))
    {
        if(!currLine.empty())
        {
            addElem(set,currLine); //добавляем в множество
        }
    }

    cout << "Данные успешно загружены" << endl;
    return true;
}

void printSet(const CustomHash& set)
{
    cout << "Текущее состояние множества" << endl;
    bool isEmpty = true;
    for(int i=0; i< set.tableSize; i++)
    {
        Node* currNode = set.buckets[i];
        while (currNode != NULL)
        {
            isEmpty = false;
            cout << currNode->val << endl;
            currNode = currNode->next;
        }
    }
    if(isEmpty)
    {
        cout << "Множество пусто" << endl;
    }
}

int main()
{
    string fPath;
    string cmd;
    string arg;

    cout << "Введите путь к файлу с данными: ";
    getline(cin, fPath);

    
    if(fPath.empty())
    {
        cout << "Ошибка. Путь к файлу не может быть пустым" << endl;
        return 1;
    }

    CustomHash mainSet;
    initializeSet(mainSet);

    if(!loadFromFile(mainSet, fPath))
    {
        freeSet(mainSet);
        return 1;
    }
    printSet(mainSet);

    while(true)
    {
        cout << "\nВведите команду (SETADD, SETDEL, SET_AT) или EXIT для выхода: ";
        cin >> cmd;

        for (char &c : cmd) 
        { c = toupper(c); }

        if(cmd == "EXIT") 
        break;

        if(cmd == "SETADD" || cmd == "SETDEL" || cmd == "SET_AT")
        {
            cout << "Введите элемент: ";
            cin >> arg;

            if(cmd == "SETADD")
            {
                if(checkElem(mainSet, arg)) {
                    cout << "Элемент " << arg << " уже существует в множестве." << endl;
                } else 
                    addElem(mainSet, arg);
                    
            } 
            else if(cmd == "SETDEL")

            {
                removeElem(mainSet, arg);
            }
            else if(cmd == "SET_AT")
            {
                if(checkElem(mainSet,arg))
                {
                    cout << "Элемент " << arg << " найден в множестве." << endl;
                }
                else {
                    cout << "Элемент " << arg << " не найден в множестве." << endl;
                }
            }
            printSet(mainSet);
        } 
        else
        {
            cout << "Ошибка. Неизвестная команда в запросе: " << cmd << endl;
        }
    }

    freeSet(mainSet);
    return 0;
}