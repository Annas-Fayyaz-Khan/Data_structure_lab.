#include <iostream>
#include <string>
using namespace std;
const int TABLE_SIZE = 10;
struct Order {
    int id;
    string customerName;
    string productName;
    bool isOccupied;
};
class ShoppingHashTable {
private:
    Order table[TABLE_SIZE];

    int hashFunction(int orderID) {
        return orderID % TABLE_SIZE;
    }

public:
    ShoppingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            table[i].id = -1;
            table[i].customerName = "";
            table[i].productName = "";
            table[i].isOccupied = false;
        }
    }

    void insertOrder(int id, string customerName, string productName) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) 
            {
                cout << "Hash Table is full! Cannot insert Order ID: " << id << endl;
                return;
            }
        }
        table[index].id = id;
        table[index].customerName = customerName;
        table[index].productName = productName;
        table[index].isOccupied = true;
    }

    void searchOrder(int id) {
        int index = hashFunction(id);
        int originalIndex = index;

        while (table[index].isOccupied) {
            if (table[index].id == id) 
            {
                cout << "Order Found at Index " << index << ": "
                     << "ID = " << table[index].id
                     << ", Customer = " << table[index].customerName
                     << ", Product = " << table[index].productName << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) break;
        }

        cout << "Order with ID " << id << " not found." << endl;
    }

    void displayTable() {
        cout << "\n--- Online Shopping Order Hash Table ---\n";
        cout << "Index\tOrder ID\tCustomer Name\tProduct Name\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) 
        {
            cout << i << "\t";
            if (table[i].isOccupied) 
            {
                cout << table[i].id << "\t\t"
                     << table[i].customerName << "\t\t"
                     << table[i].productName << endl;
            }
            else 
            {
                cout << "---\t\t---\t\t---" << endl;
            }
        }
        cout << "------------------------------------------------\n";
    }
};

int main() {
    ShoppingHashTable shop;

    shop.insertOrder(501, "Ali", "Laptop");
    shop.insertOrder(511, "Ahmed", "Mobile");
    shop.insertOrder(521, "Sara", "Headphones");
    shop.insertOrder(506, "Bilal", "Keyboard");
    shop.insertOrder(516, "Ayesha", "Mouse");
    shop.insertOrder(526, "Hassan", "Monitor");
    shop.insertOrder(508, "Fatima", "Printer");
    shop.insertOrder(518, "Usman", "Tablet");

    shop.displayTable();

    cout << "\nSearching for Order ID 518:\n";
    shop.searchOrder(518);

    return 0;
}