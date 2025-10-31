#include <iostream>
#include <string>

using namespace std;

struct CacheEntry
{
    int key;
    int val;

    unsigned long last_used_time;
};


//lru кэш - операция зануления страницы или кэширования, который вытесняет элемент,
struct LRU
{
    CacheEntry* entr;
    int capac;
    int curr_size;

    unsigned long time_counter;

};

LRU* create_cache(int cap)
{
    LRU* cache = new LRU();
    cache->capac = cap;
    cache->curr_size = 0;
    cache->time_counter = 0;

    cache->entr = new CacheEntry[cap];
    return cache;
}

void destroy_cache(LRU* cache)
{
    delete[] cache->entr;

    delete cache;
}

int find_entry_idx(LRU* cache, int key)
{
    for(int i = 0; i<cache->curr_size; i++)
    {
        if(cache->entr[i].key == key)
        {
            return i;
        }
    }
    return -1;
}

int find_lru_entry_index(LRU* cache) {
    unsigned long long min_time = cache->entr[0].last_used_time;
    int lru_index = 0;

    // Ищем элемент с минимальной меткой времени
    for (int i = 1; i < cache->curr_size; ++i) {
        if (cache->entr[i].last_used_time < min_time) {
            min_time = cache->entr[i].last_used_time;
            lru_index = i;
        }
    }
    return lru_index;
}


int get_val(LRU* cache, int key)
{
    // Увеличиваем счетчик времени при каждом доступе
    cache->time_counter++;

    int entr_idx = find_entry_idx(cache, key);
    if (entr_idx != -1)
    {
        cache->entr[entr_idx].last_used_time = cache->time_counter;
        return cache->entr[entr_idx].val; 
    }
    else
    {
        return -1;
    }
}

void set_value(LRU* cache, int key, int value) {
    // Увеличиваем счетчик времени
    cache->time_counter++;

    int entry_idx = find_entry_idx(cache, key);

    if (entry_idx != -1) {
        // Ключ уже существует.
        // Обновляем его значение и время использования.
        cache->entr[entry_idx].val = value;
        cache->entr[entry_idx].last_used_time = cache->time_counter;
    } else {

        if (cache->curr_size < cache->capac) {
         
            cache->entr[cache->curr_size].key = key;
            cache->entr[cache->curr_size].val = value;
            cache->entr[cache->curr_size].last_used_time = cache->time_counter;
            cache->curr_size++;
        } else {

            int lru_index = find_lru_entry_index(cache);
            cache->entr[lru_index].key = key;
            cache->entr[lru_index].val = value;
            cache->entr[lru_index].last_used_time = cache->time_counter;
        }
    }
}

int read_integer_safely() {
    int number;
    while (!(cin >> number)) {
        // Если ввод не удался (например, ввели буквы)
        cout << "Ошибка: Введите корректное целое число: ";
        cin.clear(); // Сбрасываем флаг ошибки
        
        cin.ignore(1024, '\n');
    }
    // Очищаем оставшуюся часть строки (
    cin.ignore(1024, '\n');
    return number;
}
int main() {
    setlocale(LC_ALL, "Russian");

    int capacity;
    int num_queries;

    cout << "Введите емкость кэша (cap): ";
    capacity = read_integer_safely();
    if (capacity <= 0) {
        cout << "Ошибка: Емкость кэша должна быть положительным числом." << endl;
        return 1;
    }

    cout << "Введите количество запросов (Q): ";
    num_queries = read_integer_safely();
    if (num_queries < 0) {
        cout << "Ошибка: Количество запросов не может быть отрицательным." << endl;
        return 1;
    }

    LRU* cache = create_cache(capacity);

    cout << "Введите запросы (например: SET 1 2 или GET 1):" << endl;

    string command;
    int key;
    int value;

    for (int i = 0; i < num_queries; ++i) {
        cin >> command;

        if (command == "SET") {
            if (!(cin >> key >> value)) {
                cout << "Ошибка: Некорректный формат SET. Ожидается: SET ключ значение" << endl;
                cin.clear();
                cin.ignore(1024, '\n');
                continue;
            }
            set_value(cache, key, value);
        } else if (command == "GET") {
            if (!(cin >> key)) {
                cout << "Ошибка: Некорректный формат GET. Ожидается: GET ключ" << endl;
                cin.clear();
                cin.ignore(1024, '\n');
                continue;
            }
            cout << get_val(cache, key) << endl;
        } else {
            cout << "Ошибка: Неизвестная команда '" << command << "'. Допустимы SET и GET." << endl;
            cin.ignore(1024, '\n');
        }
    }

    destroy_cache(cache);

    return 0;
}