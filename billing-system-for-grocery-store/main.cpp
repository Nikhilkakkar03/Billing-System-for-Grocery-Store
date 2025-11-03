#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// Structure to store grocery item details
struct Item {
    int id;
    string name;
    float price;
    int quantity;
    float total;
};

// Function declarations
void addItems(Item items[], int &count);
void displayBill(Item items[], int count);
void saveToFile(Item items[], int count);
void viewPreviousBills();

int main() {
    Item items[50]; // array of structures
    int count = 0;
    int choice;

    do {
        cout << "\n===== Grocery Store Billing System =====";
        cout << "\n1. Add Items";
        cout << "\n2. Display Bill";
        cout << "\n3. Save Bill to File";
        cout << "\n4. View Previous Bills";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addItems(items, count);
                break;
            case 2:
                displayBill(items, count);
                break;
            case 3:
                saveToFile(items, count);
                break;
            case 4:
                viewPreviousBills();
                break;
            case 5:
                cout << "\nThank you for using the Billing System!\n";
                break;
            default:
                cout << "\nInvalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

// Function to add new grocery items
void addItems(Item items[], int &count) {
    int n;
    cout << "\nEnter number of items to add: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nEnter details of item " << (count + 1) << ":\n";
        cout << "ID: ";
        cin >> items[count].id;
        cout << "Name: ";
        cin >> items[count].name;
        cout << "Price: ";
        cin >> items[count].price;
        cout << "Quantity: ";
        cin >> items[count].quantity;

        items[count].total = items[count].price * items[count].quantity;
        count++;
    }
    cout << "\nItems added successfully!\n";
}

// Function to display bill
void displayBill(Item items[], int count) {
    float grandTotal = 0;
    cout << "\n========== CUSTOMER BILL ==========\n";
    cout << left << setw(5) << "ID" << setw(15) << "Name" 
         << setw(10) << "Price" << setw(10) << "Qty" 
         << setw(10) << "Total" << endl;
    cout << "--------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(5) << items[i].id 
             << setw(15) << items[i].name 
             << setw(10) << items[i].price 
             << setw(10) << items[i].quantity 
             << setw(10) << items[i].total << endl;

        grandTotal += items[i].total;
    }

    cout << "--------------------------------------------\n";
    cout << "Grand Total: Rs. " << grandTotal << endl;
}

// Function to save bill details to a file
void saveToFile(Item items[], int count) {
    ofstream file("bills.txt", ios::app);

    if (!file) {
        cout << "\nError opening file!";
        return;
    }

    float grandTotal = 0;
    file << "\n========== BILL ==========\n";
    file << left << setw(5) << "ID" << setw(15) << "Name" 
         << setw(10) << "Price" << setw(10) << "Qty" 
         << setw(10) << "Total" << endl;

    for (int i = 0; i < count; i++) {
        file << left << setw(5) << items[i].id 
             << setw(15) << items[i].name 
             << setw(10) << items[i].price 
             << setw(10) << items[i].quantity 
             << setw(10) << items[i].total << endl;

        grandTotal += items[i].total;
    }

    file << "Grand Total: Rs. " << grandTotal << "\n";
    file.close();

    cout << "\nBill saved successfully to 'bills.txt'!\n";
}

// Function to view previously saved bills
void viewPreviousBills() {
    ifstream file("bills.txt");

    if (!file) {
        cout << "\nNo previous bills found!";
        return;
    }

    string line;
    cout << "\n===== Previous Bills =====\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}
