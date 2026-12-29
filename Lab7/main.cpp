#include <iostream>

// Узел односвязного списка
struct Node {
    int value;      // число
    Node* next;     // указатель на следующий узел
};

// Добавление элемента в конец списка.
// head передаём по ссылке (&), потому что если список пуст, нужно изменить сам head.
void addToEnd(Node*& head, int value) {
    Node* node = new Node;
    node->value = value;
    node->next = nullptr;

    if (head == nullptr) {
        head = node; // список был пуст — новый узел стал первым
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = node;
}

// Проверка одного числа: есть ли в нём две одинаковые цифры.
// count[i] хранит, сколько раз встретилась цифра i.
bool hasTwoSameDigits(int n) {
    int count[10] = {0}; // массив из десяти нулей (для цифр от 0 до 9)

    while (n > 0) {
        int digit = n % 10; // берём последнюю цифру
        count[digit]++;
        if (count[digit] >= 2) {
            return true; // эта цифра встретилась второй раз
        }
        n /= 10; // отбрасываем последнюю цифру
    }
    return false;
}

// Проверка всего списка: есть ли хоть одно число с двумя одинаковыми цифрами
bool hasAnyNumberWithSameDigits(Node* head) {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (hasTwoSameDigits(current->value)) {
            return true;
        }
    }
    return false;
}

// Поиск первой (старшей) цифры числа
int firstDigit(int n) {
    while (n >= 10) {
        n /= 10;
    }
    return n;
}

// Сортировка по невозрастанию последней цифры (пузырьковая сортировка).
// Меняем местами сами значения, а связи между узлами не трогаем — так проще.
void sortByLastDigit(Node* head) {
    if (head == nullptr) {
        return;
    }

    bool swapped;
    do {
        swapped = false;
        for (Node* current = head; current->next != nullptr; current = current->next) {
            if (current->value % 10 < current->next->value % 10) {
                int temp = current->value;
                current->value = current->next->value;
                current->next->value = temp;
                swapped = true;
            }
        }
    } while (swapped); // повторяем, пока были перестановки
}

// Удаление чисел, начинающихся с чётной цифры
void removeNumbersWithEvenFirstDigit(Node*& head) {
    // 1. Удаляем такие числа из начала списка, пока первый элемент начинается с чётной цифры
    while (head != nullptr && firstDigit(head->value) % 2 == 0) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // 2. Теперь первый элемент (если он есть) точно начинается с нечётной цифры.
    // prev — предыдущий узел, current — проверяемый узел.
    Node* prev = head;
    Node* current = head;

    while (current != nullptr) {
        if (firstDigit(current->value) % 2 == 0) {
            prev->next = current->next; // «перепрыгиваем» через удаляемый узел
            delete current;             // освобождаем его память
            current = prev->next;       // переходим к следующему
        } else {
            prev = current;             // элемент оставляем и двигаемся дальше
            current = current->next;
        }
    }
}

// Дублирование каждого числа в списке: a -> b  превращается в  a -> a -> b -> b
void duplicateAll(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next; // запоминаем следующий узел

        Node* copy = new Node;          // создаём копию текущего узла
        copy->value = current->value;
        copy->next = nextNode;          // копия указывает на следующий узел
        current->next = copy;           // вставляем копию сразу после текущего

        current = nextNode;             // переходим к следующему исходному числу (копию не трогаем)
    }
}

void printList(Node* head) {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current != head) {
            std::cout << ' ';
        }
        std::cout << current->value;
    }
    std::cout << '\n';
}

// Освобождение памяти, занятой списком
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* head = nullptr;
    int value;

    // Ввод последовательности натуральных чисел.
    // Ввод числа 0 или конца файла (Ctrl+Z, затем Enter) завершает ввод.
    while (std::cin >> value && value != 0) {
        if (value > 0) {
            addToEnd(head, value);
        }
    }

    // Если нет ни одного числа с одинаковыми цифрами — сортируем по невозрастанию последней цифры.
    // В противном случае — удаляем начинающиеся с чётной цифры и дублируем остальные.
    if (!hasAnyNumberWithSameDigits(head)) {
        sortByLastDigit(head);
    } else {
        removeNumbersWithEvenFirstDigit(head);
        duplicateAll(head);
    }

    printList(head);
    deleteList(head);

    return 0;
}
