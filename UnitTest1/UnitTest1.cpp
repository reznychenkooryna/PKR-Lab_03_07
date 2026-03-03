#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.7/ПКР РІ-13 Резниченко ЛР-3.7.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestRemoveNoScholarship)
        {
            // 1. Підготовка (Arrange): створюємо список
            Node* head = nullptr;

            // Додаємо трьох студентів
            addToEnd(head, { "Ivanov", 4.5, 2000.0 });  // Має залишитися
            addToEnd(head, { "Petrov", 3.0, 0.0 });     // МАЄ БУТИ ВИЛУЧЕНИЙ
            addToEnd(head, { "Sydorov", 4.0, 1500.0 }); // Має залишитися

            // Перевіряємо, що спочатку було 3 елементи
            int countBefore = 0;
            for (Node* curr = head; curr != nullptr; curr = curr->next) countBefore++;
            Assert::AreEqual(3, countBefore);

            // 2. Дія (Act): вилучаємо тих, хто без стипендії
            removeNoScholarship(head);

            // 3. Перевірка (Assert)
            // Має залишитися 2 студенти
            int countAfter = 0;
            for (Node* curr = head; curr != nullptr; curr = curr->next) countAfter++;
            Assert::AreEqual(2, countAfter);

            // Перевіряємо, що Petrov зник, а Sydorov тепер іде після Ivanov
            Assert::AreEqual(std::string("Ivanov"), head->data.surname);
            Assert::AreEqual(std::string("Sydorov"), head->next->data.surname);
            Assert::IsNull(head->next->next); // Список має закінчуватися

            // Очищення пам'яті після тесту
            deleteList(head);
        }
	};
}
