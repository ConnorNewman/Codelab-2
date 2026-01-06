#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>  // for std::transform

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Struct to represent each drink item
struct Drink {
    string name;
    string code;      // Stored in uppercase for consistency
    int price;        // Price in pence
    int stock;
};

// Denominations for change in pence
vector<int> denominations = {200, 100, 50, 20, 10};

// Helper: convert string to lowercase
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// Function to calculate and format change in coins
string getChange(int change) {
    string res = "";
    for (int d : denominations) {
        int count = change / d;
        change %= d;
        if (count > 0) {
            res += to_string(count) + " x " + to_string(d) + "p, ";
        }
    }
    if (res.empty()) return "0";
    res.erase(res.length() - 2);
    return res;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);  // Fix £ symbol on Windows
#endif

    srand(static_cast<unsigned int>(time(NULL)));

    // ASCII ART WELCOME SCREEN
    cout << R"(
________________________________________
|                                      |
|     [ DRINKS VENDING MACHINE ]       |
|--------------------------------------|
|   [ Coke ]   [ Pepsi ]   [ Water ]   |
|    ______     ______     ______      |
|   |      |   |      |   |      |     |
|   |  A1  |   |  A2  |   |  A3  |     |
|   |______|   |______|   |______|     |
|                                      |
|      [ Juice ]        [ Tea ]        |
|       ______           ______        |
|      |      |         |      |       |
|      |  A4  |         |  A5  |       |
|      |______|         |______|       |
|--------------------------------------|
| (A1) Coke (A2) Pepsi (A3) Water      |
| (A4) Juice (A5) Tea                  |
|--------------------------------------|
| Coin Slot: [ O ]                     |
| Card Reader: [====]                  |
|______________________________________|
)" << endl;

    cout << "Welcome! Please select your drink.\n" << endl;

    // Initialize drinks - codes stored in uppercase
    vector<Drink> drinks = {
        {"Coke",   "A1", 120, rand() % 11},
        {"Pepsi",  "A2", 110, rand() % 11},
        {"Water",  "A3",  80, rand() % 11},
        {"Juice",  "A4", 150, rand() % 11},
        {"Tea",    "A5",  90, rand() % 11}
    };

    // Display menu
    cout << "Available Drinks:" << endl;
    for (const auto& d : drinks) {
        cout << d.code << ": " << d.name << " - £" << (d.price / 100.0) << " - Stock: " << d.stock << endl;
    }
    cout << endl;

    // Payment method - case insensitive
    string method;
    cout << "Payment method: cash or card? ";
    cin >> method;
    string methodLower = toLower(method);

    if (methodLower != "cash" && methodLower != "card") {
        cout << "Invalid payment method." << endl;
        return 1;
    }

    int total = 0; // Total in pence

    if (methodLower == "cash") {
        cout << "\nInsert coins (10, 20, 50, 100(for £1 coins), 200(for £2 coins) pence) or 0 to finish:" << endl;
        while (true) {
            int coin;
            cin >> coin;
            if (coin == 0) break;
            if (coin == 10 || coin == 20 || coin == 50 || coin == 100 || coin == 200) {
                total += coin;
                cout << "Inserted: £" << (total / 100.0) << endl;
            } else {
                cout << "Invalid coin. Accepted: 10p, 20p, 50p, £1, £2" << endl;
            }
        }
    } else { // card
        double amount;
        cout << "\nEnter amount to charge (GBP): £";
        cin >> amount;
        total = static_cast<int>(amount * 100 + 0.5);
        cout << "Card charged: £" << (total / 100.0) << endl;
    }

    cout << "\nTotal inserted: £" << (total / 100.0) << endl << endl;

    // Main selection loop
    while (true) {
        string code;
        cout << "Enter drink code (or 'q' to quit and refund): ";
        cin >> code;

        string codeLower = toLower(code);

        if (codeLower == "q") {
            cout << "\nTransaction cancelled." << endl;
            cout << "Refund: £" << (total / 100.0) << " - " << getChange(total) << endl;
            break;
        }

        bool found = false;
        for (auto& d : drinks) {
            if (toLower(d.code) == codeLower) {  // Case-insensitive match
                found = true;
                if (d.stock == 0) {
                    cout << "\nSorry, " << d.name << " is out of stock." << endl;
                    cout << "Choose another (enter new code) or type 'r' for refund: ";
                    string choice;
                    cin >> choice;
                    if (toLower(choice) == "r") {
                        cout << "Refund: £" << (total / 100.0) << " - " << getChange(total) << endl;
                        return 0;
                    }
                    break;
                }
                if (total < d.price) {
                    cout << "\nInsufficient funds. Need £" << (d.price / 100.0)
                         << ", you have £" << (total / 100.0) << endl;
                    if (methodLower == "cash") {
                        cout << "Add more coins? (a)dd or (r)efund: ";
                        string choice;
                        cin >> choice;
                        if (toLower(choice) == "r") {
                            cout << "Refund: £" << (total / 100.0) << " - " << getChange(total) << endl;
                            return 0;
                        } else {
                            cout << "Insert additional coins (0 to stop):" << endl;
                            while (true) {
                                int coin;
                                cin >> coin;
                                if (coin == 0) break;
                                if (coin == 10 || coin == 20 || coin == 50 || coin == 100 || coin == 200) {
                                    total += coin;
                                    cout << "Total now: £" << (total / 100.0) << endl;
                                } else {
                                    cout << "Invalid coin." << endl;
                                }
                            }
                        }
                    } else {
                        cout << "Card payment cannot be increased. Refunding full amount." << endl;
                        cout << "Refund: £" << (total / 100.0) << endl;
                        return 0;
                    }
                    break;
                }

                // Success!
                cout << "\n*** " << d.name << " dispensed! Enjoy your drink! ***" << endl;
                d.stock--;
                int change = total - d.price;
                if (change > 0) {
                    cout << "Change: £" << (change / 100.0) << " - " << getChange(change) << endl;
                } else {
                    cout << "No change due." << endl;
                }
                return 0;
            }
        }

        if (!found) {
            cout << "Invalid code. Please try again." << endl;
        }
    }

    return 0;
}