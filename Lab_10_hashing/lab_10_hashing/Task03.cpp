#include <iostream>
#include <string>
using namespace std;
const int TABLE_SIZE = 10;
struct Registration {
    int id;
    string studentName;
    string courseCode;
    bool isOccupied;
};

class UniversityHashTable {
private:
    Registration table[TABLE_SIZE];

    int hashFunction(int regID) 
    {
        return regID % TABLE_SIZE;
    }

public:
    UniversityHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            table[i].id = -1;
            table[i].studentName = "";
            table[i].courseCode = "";
            table[i].isOccupied = false;
        }
    }

    void insertRegistration(int id, string studentName, string courseCode) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) 
        {
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) 
            {
                cout << "Hash Table is full! Cannot insert Registration ID: " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].studentName = studentName;
        table[index].courseCode = courseCode;
        table[index].isOccupied = true;
    }

    void searchRegistration(int id) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            if (table[index].id == id) 
            {
                cout << "Registration Found at Index " << index << ": "
                     << "ID = " << table[index].id
                     << ", Student = " << table[index].studentName
                     << ", Course = " << table[index].courseCode << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) break;
        }

        cout << "Registration with ID " << id << " not found." << endl;
    }

    void displayTable() {
        cout << "\n--- University Course Registration Hash Table ---\n";
        cout << "Index\tReg ID\t\tStudent Name\tCourse Code\n";
        cout << "-----------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            cout << i << "\t";
            if (table[i].isOccupied) 
            {
                cout << table[i].id << "\t\t"
                     << table[i].studentName << "\t\t"
                     << table[i].courseCode << endl;
            } 
            else 
            {
                cout << "---\t\t---\t\t---" << endl;
            }
        }
        cout << "-----------------------------------------\n";
    }
};

int main() 
{
    UniversityHashTable university;

    university.insertRegistration(401, "Usman", "CS101");
    university.insertRegistration(411, "Fatima", "AI201");
    university.insertRegistration(421, "Hamza", "SE301");
    university.insertRegistration(406, "Zain", "CS102");
    university.insertRegistration(416, "Maryam", "AI202");
    university.insertRegistration(426, "Hassan", "SE302");
    university.insertRegistration(408, "Ayesha", "CS103");

    university.displayTable();

    cout << "\nSearching for Registration ID 426:\n";
    university.searchRegistration(426);

    return 0;
}