#include <iostream>
#include <string>
using namespace std;
const int TABLE_SIZE = 10;

struct Patient {
    int id;
    string name;
    string disease;
    bool isOccupied;
};
class HospitalHashTable {
private:
    Patient table[TABLE_SIZE];

    int hashFunction(int patientID) 
    {
        return patientID % TABLE_SIZE;
    }

public:
    HospitalHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i].id = -1;
            table[i].name = "";
            table[i].disease = "";
            table[i].isOccupied = false;
        }
    }

    void insertPatient(int id, string name, string disease) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied){
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) 
            {
                cout << "Hash Table is full! Cannot insert Patient ID: " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].disease = disease;
        table[index].isOccupied = true;
    }

    void searchPatient(int id) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            if (table[index].id == id) 
            {
                cout << "Patient Found at Index " << index << ": "
                     << "ID = " << table[index].id
                     << ", Name = " << table[index].name
                     << ", Disease = " << table[index].disease << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) break;
        }

        cout << "Patient with ID " << id << " not found." << endl;
    }

    void displayTable() {
        cout << "\n--- Hospital Patient Hash Table ---\n";
        cout << "Index\tPatient ID\tName\t\tDisease\n";
        cout << "------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            cout << i << "\t";
            if (table[i].isOccupied) 
            {
                cout << table[i].id << "\t\t"
                     << table[i].name << "\t\t"
                     << table[i].disease << endl;
            } 
            else 
            {
                cout << "---\t\t---\t\t---" << endl;
            }
        }
        cout << "----------------------------------------\n";
    }
};

int main() 
{
    HospitalHashTable hospital;

    hospital.insertPatient(201, "Ahmed", "Fever");
    hospital.insertPatient(211, "Sara", "Flu");
    hospital.insertPatient(221, "Ali", "Diabetes");
    hospital.insertPatient(205, "Hassan", "Allergy");
    hospital.insertPatient(215, "Ayesha", "Asthma");
    hospital.insertPatient(208, "Bilal", "Fever");

    hospital.displayTable();

    cout << "\nSearching for Patient ID 221:\n";
    hospital.searchPatient(221);

    return 0;
}