#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_WORDS_TASK1 = 2000;
const int MAX_TEXT_SIZE_TASK2 = 10 * 1024; // 10 КБ в байтах
// При размере текста до 10 КБ не может быть больше 5120 слов (слово из 1 буквы + пробел).
const int MAX_WORDS_TASK2 = 10000;

// Проверяем, является ли символ английской буквой.
bool isEnglishLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

char toLowerLetter(char c) {
    if (c >= 'A' && c <= 'Z') {
        return char(c - 'A' + 'a');
    }
    return c;
}

string toUpperString(const string& s) {
    string result = "";
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c >= 'a' && c <= 'z') {
            c = char(c - 'a' + 'A');
        }
        result += c;
    }
    return result;
}

// Гласные: a, e, i, o, u (буква y здесь считается согласной).
bool isVowel(char c) {
    c = toLowerLetter(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

bool isConsonant(char c) {
    return isEnglishLetter(c) && !isVowel(c);
}

// Ищем count соседних букв в слове, стоящих в строгом алфавитном порядке.
// Возвращаем позицию начала сочетания или -1, если такого сочетания нет.
int findOrderedLetters(const string& word, int count) {
    int n = (int)word.length();
    if (n < count) {
        return -1;
    }

    for (int i = 0; i <= n - count; i++) {
        bool good = true;
        for (int j = 0; j < count - 1; j++) {
            if (word[i + j] >= word[i + j + 1]) {
                good = false;
            }
        }
        if (good) {
            return i;
        }
    }
    return -1;
}

// Читает из файла следующее слово (только английские буквы) и переводит его в нижний регистр.
bool readNextWord(ifstream& input, string& word) {
    char c;
    word = "";

    while (input.get(c)) {
        if (isEnglishLetter(c)) {
            word += toLowerLetter(c);
        } else if (word != "") {
            return true;
        }
    }

    return word != "";
}

bool containsWord(const string words[], int count, const string& word) {
    for (int i = 0; i < count; i++) {
        if (words[i] == word) {
            return true;
        }
    }
    return false;
}

// Обычная сортировка пузырьком: по возрастанию длины слова.
void sortByLength(string words[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (words[j].length() > words[j + 1].length()) {
                string temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Обычная сортировка пузырьком: в алфавитном порядке.
void sortAlphabetically(string words[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (words[j] > words[j + 1]) {
                string temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Переводит небольшое неотрицательное число из строки (нужно для ввода N).
int parseSmallNumber(const string& text) {
    if (text == "" || text.length() > 4) {
        return -1;
    }

    int result = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
        result = result * 10 + (text[i] - '0');
    }
    return result;
}

// ======================= ПОДЗАДАЧА 1 =======================

void task1() {
    cout << "Enter N (from 1 to 2000): ";
    string nText;
    getline(cin, nText);
    int n = parseSmallNumber(nText);

    if (n < 1 || n > 2000) {
        cout << "Incorrect N." << endl;
        return;
    }

    cout << "Enter input file name: ";
    string inputName;
    getline(cin, inputName);

    ifstream input(inputName.c_str());
    if (!input.is_open()) {
        cout << "Cannot open input file." << endl;
        return;
    }

    // Здесь храним только РАЗНЫЕ подходящие слова (в нижнем регистре).
    string found[MAX_WORDS_TASK1];
    int foundCount = 0;
    string word;

    while (readNextWord(input, word)) {
        bool hasThreeLetters = findOrderedLetters(word, 3) != -1;
        bool alreadyFound = containsWord(found, foundCount, word);

        if (hasThreeLetters && !alreadyFound && foundCount < MAX_WORDS_TASK1) {
            found[foundCount] = word;
            foundCount++;
        }
    }
    input.close();

    // Сортируем все найденные разные слова по длине и берём первые N.
    sortByLength(found, foundCount);

    cout << "Enter output file name: ";
    string outputName;
    getline(cin, outputName);

    ofstream output(outputName.c_str());
    if (!output.is_open()) {
        cout << "Cannot open output file." << endl;
        return;
    }

    int wordsToWrite = n;
    if (foundCount < wordsToWrite) {
        wordsToWrite = foundCount; // если подходящих слов меньше N, записываем все
    }

    for (int i = 0; i < wordsToWrite; i++) {
        output << found[i] << '\n';
    }
    output.close();

    cout << "Done. Words written: " << wordsToWrite << endl;
}

// ======================= ПОДЗАДАЧА 2 =======================

// Разбивает текст на слова из английских букв, сразу переводя их в нижний регистр.
int splitIntoWords(const string& text, string words[]) {
    string current = "";
    int count = 0;

    for (int i = 0; i < (int)text.length(); i++) {
        if (isEnglishLetter(text[i])) {
            current += toLowerLetter(text[i]);
        } else if (current != "") {
            words[count] = current;
            count++;
            current = "";
        }
    }

    if (current != "") {
        words[count] = current;
        count++;
    }

    return count;
}

bool hasEqualWords(const string words[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (words[i] == words[j]) {
                return true;
            }
        }
    }
    return false;
}

string removeVowels(const string& word) {
    string result = "";
    for (int i = 0; i < (int)word.length(); i++) {
        if (!isVowel(word[i])) {
            result += word[i];
        }
    }
    return result;
}

int countVowels(const string& word) {
    int count = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        if (isVowel(word[i])) {
            count++;
        }
    }
    return count;
}

string doubleConsonants(const string& word) {
    string result = "";
    for (int i = 0; i < (int)word.length(); i++) {
        result += word[i];
        if (isConsonant(word[i])) {
            result += word[i];
        }
    }
    return result;
}

void task2() {
    cout << "Enter an English text string (up to 10 KB): ";
    string text;
    getline(cin, text);

    if ((int)text.length() > MAX_TEXT_SIZE_TASK2) {
        cout << "The text is larger than 10 KB." << endl;
        return;
    }

    string words[MAX_WORDS_TASK2];
    int count = splitIntoWords(text, words);

    if (hasEqualWords(words, count)) {
        cout << "Equal words found. Removing vowels:" << endl;

        // Слова, состоящие только из гласных, становятся пустыми — пропускаем их.
        int newCount = 0;
        for (int i = 0; i < count; i++) {
            string changed = removeVowels(words[i]);
            if (changed != "") {
                words[newCount] = changed;
                newCount++;
            }
        }
        count = newCount;
    } else {
        cout << "No equal words. Doubling consonants where vowels <= 3:" << endl;

        for (int i = 0; i < count; i++) {
            if (countVowels(words[i]) <= 3) {
                words[i] = doubleConsonants(words[i]);
            }
        }
    }

    sortAlphabetically(words, count);

    for (int i = 0; i < count; i++) {
        cout << words[i] << '\n';
    }
}

// ======================= ПОДЗАДАЧА 3 =======================

void writeWordTask3(const string& word, ofstream& output) {
    string upperWord = toUpperString(word);
    int position = findOrderedLetters(upperWord, 4);

    if (position != -1) {
        // Если сочетаний несколько, берём первое из них.
        string letters = upperWord.substr(position, 4);
        output << upperWord << "(" << letters << ")";
    } else {
        // Неподходящее слово записываем совершенно таким, каким оно было в исходнике.
        output << word;
    }
}

void task3() {
    ifstream input("input.txt", ios::in | ios::binary);
    if (!input.is_open()) {
        cout << "Cannot open input.txt" << endl;
        return;
    }

    ofstream output("output.txt", ios::out | ios::binary | ios::trunc);
    if (!output.is_open()) {
        cout << "Cannot open output.txt for writing." << endl;
        input.close();
        return;
    }

    string word = "";
    char c;

    // Читаем посимвольно, чтобы сохранить все пробелы, переносы строк и знаки препинания.
    while (input.get(c)) {
        if (isEnglishLetter(c)) {
            word += c; // пока просто накапливаем слово в исходном виде
        } else {
            if (word != "") {
                writeWordTask3(word, output);
                word = "";
            }
            output.put(c); // записываем пробел или знак препинания без изменений
        }
    }

    if (word != "") {
        writeWordTask3(word, output);
    }

    input.close();
    output.close();
    cout << "Done. Result written to output.txt" << endl;
}

int main() {
    string choice;

    while (true) {
        cout << endl;
        cout << "1 - Task 1" << endl;
        cout << "2 - Task 2" << endl;
        cout << "3 - Task 3" << endl;
        cout << "0 - Exit" << endl;
        cout << "Choose task: ";

        if (!getline(cin, choice)) {
            break;
        }

        if (choice == "1") {
            task1();
        } else if (choice == "2") {
            task2();
        } else if (choice == "3") {
            task3();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Unknown choice. Try again." << endl;
        }
    }

    return 0;
}
