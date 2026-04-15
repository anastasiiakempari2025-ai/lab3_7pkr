#include <iostream>
#include <fstream>
#include <string>

// Структура вузла списку
struct Node {
    int data;       // Інформаційне поле
    Node* next;     // Вказівник на наступний елемент
};

// Функція для створення нового вузла (допоміжна)
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

// 1. Формування списку (додавання в кінець)
void appendNode(Node*& head, int value) {
    if (head == nullptr) {
        head = createNode(value);
    }
    else {
        Node* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = createNode(value);
    }
}

// 2. Друк списку
void printList(const std::string& label, Node* head) {
    std::cout << label << ": ";
    if (head == nullptr) {
        std::cout << "Empty list" << std::endl;
        return;
    }
    Node* temp = head;
    while (temp != nullptr) {
        std::cout << temp->data << " -> ";
        temp = temp->next;
    }
    std::cout << "NULL" << std::endl;
}

// 3. Функція, що повертає підсписок (від N до N+K)
Node* copySublist(Node* head, int n, int k) {
    Node* newList = nullptr;
    Node* current = head;
    int currentIndex = 1;

    // Шукаємо початок (елемент N)
    while (current != nullptr && currentIndex < n) {
        current = current->next;
        currentIndex++;
    }

    // Копіюємо елементи від N до N+K
    int count = 0;
    while (current != nullptr && count <= k) {
        appendNode(newList, current->data);
        current = current->next;
        count++;
    }
    return newList;
}

// 4. Очищення пам'яті
void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* mainList = nullptr;
    int choice, val, N, K;

    std::cout << "1. Input from keyboard\n2. Input from file\nChoice: ";
    std::cin >> choice;

    if (choice == 1) {
        std::cout << "Enter count of elements: ";
        int count; std::cin >> count;
        for (int i = 0; i < count; i++) {
            std::cin >> val;
            appendNode(mainList, val);
        }
    }
    else {
        std::ifstream file("input.txt");
        while (file >> val) appendNode(mainList, val);//читання чисел до кінця файлу
        file.close();
    }

    printList("Original List", mainList);

    std::cout << "Enter start index N and offset K: ";
    std::cin >> N >> K;

    Node* subList = copySublist(mainList, N, K);

    printList("Sublist (N to N+K)", subList);

    clearList(mainList);
    clearList(subList);

    return 0;
}