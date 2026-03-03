#include <iostream>
#include <string>
#include <iomanip>

// Структура даних про студента
struct Student {
    std::string surname;
    double averageGrade;
    double scholarship;
};

// Вузол однозв'язного списку
struct Node {
    Student data;
    Node* next;
};

// --- Підпрограми для роботи зі списком ---

// 1. Додавання в кінець списку (для формування)
void addToEnd(Node*& head, Student s) {
    Node* newNode = new Node{ s, nullptr };
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) temp = temp->next;
    temp->next = newNode;
}

// 2. Друк списку
void printList(Node* head, const std::string& title) {
    std::cout << "\n--- " << title << " ---" << std::endl;
    if (!head) {
        std::cout << "List is empty." << std::endl;
        return;
    }
    std::cout << std::left << std::setw(15) << "Surname"
        << std::setw(10) << "Grade"
        << std::setw(10) << "Scholarship" << std::endl;

    Node* curr = head;
    while (curr) {
        std::cout << std::left << std::setw(15) << curr->data.surname
            << std::setw(10) << curr->data.averageGrade
            << std::setw(10) << curr->data.scholarship << std::endl;
        curr = curr->next;
    }
}

// 3. Пошук студентів із заданим балом (повертає НОВИЙ список)
Node* findStudentsByGrade(Node* head, double targetGrade) {
    Node* newList = nullptr;
    Node* curr = head;
    while (curr) {
        if (curr->data.averageGrade == targetGrade) {
            addToEnd(newList, curr->data);
        }
        curr = curr->next;
    }
    return newList;
}

// 4. Вилучення студентів без стипендії (змінює існуючий список)
void removeNoScholarship(Node*& head) {
    while (head != nullptr && head->data.scholarship <= 0) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    if (head == nullptr) return;

    Node* curr = head;
    while (curr->next != nullptr) {
        if (curr->next->data.scholarship <= 0) {
            Node* temp = curr->next;
            curr->next = curr->next->next;
            delete temp;
        }
        else {
            curr = curr->next;
        }
    }
}

// 5. Очищення пам'яті
void deleteList(Node*& head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* studentsHead = nullptr;
    int n;

    std::cout << "Enter number of students: ";
    std::cin >> n;

    for (int i = 0; i < n; ++i) {
        Student s;
        std::cout << "Surname, Grade, Scholarship for student " << i + 1 << ": ";
        std::cin >> s.surname >> s.averageGrade >> s.scholarship;
        addToEnd(studentsHead, s);
    }

    // Друкуємо вхідний список
    printList(studentsHead, "Initial List");

    // Пошук за балом
    double searchGrade;
    std::cout << "\nEnter grade to search for: ";
    std::cin >> searchGrade;
    Node* filteredByGrade = findStudentsByGrade(studentsHead, searchGrade);
    printList(filteredByGrade, "Students with specified grade");

    // Вилучення тих, хто без стипендії
    removeNoScholarship(studentsHead);
    printList(studentsHead, "List after removing students without scholarship");

    // Очищення
    deleteList(studentsHead);
    deleteList(filteredByGrade);

    return 0;
}