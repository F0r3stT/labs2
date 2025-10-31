#include <iostream>
#include <string>

const int CAPAC = 500;
using namespace std;

struct TStack {
    string tags[CAPAC];
    int top_idx;

    TStack() { top_idx = -1; }

    void push(const string& tag_name) {
        if (top_idx < CAPAC - 1)
            tags[++top_idx] = tag_name;
    }

    void pop() {
        if (top_idx > -1)
            top_idx--;
    }

    string back() {
        if (top_idx > -1)
            return tags[top_idx];
        return "";
    }

    bool empty() {
         return top_idx == -1; 
        }
};


//является ли строка корректной XML-строкой
bool is_correct_xml(const string& xml_line) {
    TStack t_stack;
    int curr_pos = 0;
    const int line_len = xml_line.length();

    while (curr_pos < line_len) {
        if (xml_line[curr_pos] != '<') {
            return false;
        }

        size_t end_brack_pos = xml_line.find('>', curr_pos);
        if (end_brack_pos == string::npos) {
            return false;
        }

        int tag_start = curr_pos + 1;
        int tag_len = end_brack_pos - tag_start;
        string tag_cont = xml_line.substr(tag_start, tag_len);

        if (tag_cont.empty())
            return false;

//<a></a><a><ab*<$ab><c></c></a><a></a><a></a><a></a>

        if (tag_cont[0] == '/') { //закрывающий тег
            string tag_name = tag_cont.substr(1);
            if (tag_name.empty())
                return false;

            if (t_stack.empty() || t_stack.back() != tag_name)
                return false;

            t_stack.pop();

        } 
        else 
        {
            //открывающий тег
            string tag_name = tag_cont;

            for (char symbol : tag_name) {
                if (!(symbol >= 'a' && symbol <= 'z'))
                    return false;
            }

            t_stack.push(tag_name);
        }

        curr_pos = end_brack_pos + 1;
    }
    return t_stack.empty();
}


int main() {
    string damage_line;
    const string poss_chars = "abcdefghijklmnopqrstuvwxyz<>/";

    cout << "Введите строку: ";
    while (getline(cin, damage_line)) {
        //cначала проверяем, корректна ли строка
        if (is_correct_xml(damage_line)) {
            cout << "\nСтрока корректна!" << endl;
            continue;
        }

        bool found_fix = false;
        //пробуем исправить по одному символу
        for (int char_idx = 0; char_idx < (int)damage_line.length() && !found_fix; char_idx++) {
            char orig_char = damage_line[char_idx];

            for (char new_char : poss_chars) {
                if (orig_char == new_char)
                    continue;

                string candidate_line = damage_line;
                candidate_line[char_idx] = new_char;

                if (is_correct_xml(candidate_line)) {
                    cout << "\nИСПРАВЛЕНИЕ НАЙДЕНО" << endl;
                    cout << "Оригинал:  " << damage_line << endl;
                    cout << "Результат: " << candidate_line << endl;
                    found_fix = true;
                    break;
                }
            }
        }

        if (!found_fix) {
            cout << "\nСтрока некорректна и не подлежит исправлению " << endl;
            cout << "Оригинал: " << damage_line << endl;
        }
        cout << "\nВведите следующую строку: ";
    }
    return 0;
}
