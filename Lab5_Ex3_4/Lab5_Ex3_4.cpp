#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <locale>

// Класс книги
class Book
{
    std::string name;
    std::string author;
    int year;
public:
    Book(const std::string& n, const std::string& a, int y)
        : name(n), author(a), year(y) {
    }

    std::string getName() const { return name; }
    std::string getAuthor() const { return author; }
    int getYear() const { return year; }
};

// Функтор сортировки: сначала по автору, потом по названию
struct BookSorter
{
    bool operator()(Book* lhs, Book* rhs) const
    {
        if (lhs->getAuthor() != rhs->getAuthor())
            return lhs->getAuthor() < rhs->getAuthor();
        return lhs->getName() < rhs->getName();
    }
};

// Функтор поиска по диапазону года
struct BookFinder
{
    int yearFrom;
    int yearTo;

    BookFinder(int from, int to) : yearFrom(from), yearTo(to) {}

    bool operator()(Book* b) const
    {
        return b->getYear() >= yearFrom && b->getYear() <= yearTo;
    }
};

int main() {
    setlocale(LC_ALL, "RUSSIAN");

    // Создаём коллекцию книг
    std::vector<Book*> books;
    books.push_back(new Book("Война и мир", "Толстой Л.Н.", 2010));
    books.push_back(new Book("Подросток", "Достоевский Ф.М.", 2004));
    books.push_back(new Book("Обрыв", "Гончаров И.А.", 2010));
    books.push_back(new Book("Анна Каренина", "Толстой Л.Н.", 1999));
    books.push_back(new Book("Обыкновенная история", "Гончаров И.А.", 2011));
    books.push_back(new Book("Утраченные иллюзии", "Бальзак О.", 2009));
    books.push_back(new Book("Оливер Твист", "Диккенс Ч.", 2001));
    books.push_back(new Book("Фауст", "Гёте И.В.", 2010));
    books.push_back(new Book("Лилия долины", "Бальзак О.", 1998));

    // Сортировка книг с использованием функтора
    std::cout << "\nКниги в алфавитном порядке:\n\n";
    BookSorter book_sorter;
    std::sort(books.begin(), books.end(), book_sorter);
    for (Book* b : books)
    {
        std::cout << b->getAuthor() << " \"" << b->getName() << "\"\n";
    }

    // Поиск книг по диапазону года с использованием функтора
    BookFinder book_finder(2005, 2014);
    std::cout << "\nКниги в диапазоне года издания 2005 - 2014:\n\n";
    auto finder = std::find_if(books.begin(), books.end(), book_finder);
    while (finder != books.end())
    {
        std::cout << (*finder)->getAuthor() << " \"" << (*finder)->getName() << "\"\n";
        // Ищем следующую книгу, удовлетворяющую условию
        finder = std::find_if(++finder, books.end(), book_finder);
    }

    // Подсчёт книг новее 2009 года с использованием STL алгоритма
    int countRecent = std::count_if(books.begin(), books.end(),
        [](Book* b) { return b->getYear() > 2009; });
    std::cout << "\nКоличество книг новее 2009 года: " << countRecent << "\n";

    // Очистка динамически выделенной памяти
    for (Book* b : books)
        delete b;

    return 0;
}