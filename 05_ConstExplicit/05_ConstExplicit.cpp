#include <iostream>
using namespace std;

#include <iostream>
#include <string>
using namespace std;

class Book
{
    string author;
    string title;
    string publisher;
    int year;
    int pages;

public:
    Book() : author("N/A"), title("N/A"), publisher("N/A"), year(0), pages(0) {}
    Book(string author, string title, string publisher, int year, int pages) : author(author), title(title), publisher(publisher), year(year), pages(pages) {}
    explicit Book(string author) : author(author) {}


    string getAuthor() const
    {
        return author;
    }

    string getPublisher() const
    {
        return publisher;
    }

    int getYear() const
    {
        return year;
    }

    void Print() const
    {
        cout << "Author: " << author << endl;
        cout << "Title: " << title << endl;
        cout << "Publisher: " << publisher << endl;
        cout << "Year: " << year << endl;
        cout << "Pages: " << pages << endl;
        cout << endl;
    }
};

int main()
{
    const int size = 4;
    Book books[size] =
    {
        Book("Taras Shevchenko", "Kobzar", "Ranok", 2018, 320),
        Book("Ivan Franko", "Zakhar Berkut", "Vydavnytstvo Staroho Leva", 2021, 256),
        Book("Taras Shevchenko", "Selected Poems", "Ranok", 2023, 190),
        Book("Ivan Kotlarevskii", "Eneida", "Ranok", 2015, 280)
    };

    string searchAuthor = "Taras Shevchenko";
    cout << "Books by author: " << searchAuthor << endl;
    for (int i = 0; i < size; i++)
    {
        if (books[i].getAuthor() == searchAuthor)
        {
            books[i].Print();
        }
    }

    string searchPublisher = "Ranok";
    cout << "Books by publisher: " << searchPublisher << endl;
    for (int i = 0; i < size; i++)
    {
        if (books[i].getPublisher() == searchPublisher)
        {
            books[i].Print();
        }
    }

    int afterYear = 2019;
    cout << "Books published after year: " << afterYear << endl;
    for (int i = 0; i < size; i++)
    {
        if (books[i].getYear() > afterYear)
        {
            books[i].Print();
        }
    }

}