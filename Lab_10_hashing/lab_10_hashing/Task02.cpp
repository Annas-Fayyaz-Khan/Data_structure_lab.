#include <iostream>
#include <string>
using namespace std;
const int TABLE_SIZE = 10;
struct Book {
    int id;
    string title;
    string author;
    bool isOccupied;
};

class LibraryHashTable {
private:
    Book table[TABLE_SIZE];

    int hashFunction(int bookID) 
    {
        return bookID % TABLE_SIZE;
    }

public:
    LibraryHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            table[i].id = -1;
            table[i].title = "";
            table[i].author = "";
            table[i].isOccupied = false;
        }
    }

    void insertBook(int id, string title, string author) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) 
            {
                cout << "Hash Table is full! Cannot insert Book ID: " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].title = title;
        table[index].author = author;
        table[index].isOccupied = true;
    }

    void searchBook(int id) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            if (table[index].id == id) 
            {
                cout << "Book Found at Index " << index << ": "
                     << "ID = " << table[index].id
                     << ", Title = " << table[index].title
                     << ", Author = " << table[index].author << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) break;
        }

        cout << "Book with ID " << id << " not found." << endl;
    }
    void displayTable() {
        cout << "\n--- Library Book Hash Table ---\n";
        cout << "Index\tBook ID\t\tBook Title\t\tAuthor Name\n";
        cout << "-----------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            cout << i << "\t";
            if (table[i].isOccupied) 
            {
                cout << table[i].id << "\t\t"
                     << table[i].title << "\t\t"
                     << table[i].author << endl;
            } 
            else 
            {
                cout << "---\t\t---\t\t\t---" << endl;
            }
        }
        cout << "--------------------------------------------------------\n";
    }
};

int main() 
{
    LibraryHashTable library;

    library.insertBook(301, "Data Structures", "Mark Allen");
    library.insertBook(311, "C++ Programming", "Bjarne");
    library.insertBook(321, "Database Systems", "Elmasri");
    library.insertBook(305, "Computer Networks", "Tanenbaum");
    library.insertBook(315, "Operating Systems", "Galvin");
    library.insertBook(308, "Artificial Intelligence", "Russell");

    library.displayTable();

    cout << "\nSearching for Book ID 321:\n";
    library.searchBook(321);

    return 0;
}