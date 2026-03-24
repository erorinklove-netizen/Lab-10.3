#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Структура товару
struct Product {
    string name;
    string shop;
    double price;
    int quantity;
    string unit;
};

// Логіка порівняння для пошуку (її ж використаємо в тестах)
bool isMatch(string recordValue, string searchQuery) {
    return recordValue == searchQuery;
}

void addProduct(const string& filename) {
    ofstream file(filename, ios::app);
    if (!file.is_open()) return;

    Product p;
    cout << "\n--- Adding New Product ---\n";
    cout << "Name: "; cin >> p.name;
    cout << "Shop: "; cin >> p.shop;
    cout << "Price per unit: "; cin >> p.price;
    cout << "Quantity: "; cin >> p.quantity;
    cout << "Unit (kg/pcs/pack): "; cin >> p.unit;

    file << p.name << " " << p.shop << " " << p.price << " " << p.quantity << " " << p.unit << endl;
    file.close();
    cout << "Product added successfully!\n";
}

void displayAll(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file.\n";
        return;
    }

    Product p;
    cout << "\n" << left << setw(15) << "Name" << setw(15) << "Shop" << setw(10) << "Price" << setw(10) << "Qty" << "Unit" << endl;
    cout << string(55, '-') << endl;

    while (file >> p.name >> p.shop >> p.price >> p.quantity >> p.unit) {
        cout << left << setw(15) << p.name << setw(15) << p.shop << setw(10) << p.price << setw(10) << p.quantity << p.unit << endl;
    }
    file.close();
}

void search(const string& filename, bool searchByShop) {
    ifstream file(filename);
    string query;
    cout << "Enter " << (searchByShop ? "shop" : "product") << " name to find: "; cin >> query;

    Product p;
    bool found = false;
    while (file >> p.name >> p.shop >> p.price >> p.quantity >> p.unit) {
        if (isMatch(searchByShop ? p.shop : p.name, query)) {
            cout << "-> Found: " << p.name << " | Shop: " << p.shop << " | Price: " << p.price << " | Qty: " << p.quantity << " " << p.unit << endl;
            found = true;
        }
    }
    if (!found) cout << "No matches found.\n";
    file.close();
}

int main() {
    string filename = "products.txt";
    int choice;

    while (true) {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add Product\n";
        cout << "2. View All Products\n";
        cout << "3. Search by Product Name\n";
        cout << "4. Search by Shop Name\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1: addProduct(filename); break;
        case 2: displayAll(filename); break;
        case 3: search(filename, false); break;
        case 4: search(filename, true); break;
        default: cout << "Invalid choice!\n";
        }
    }
    return 0;
}