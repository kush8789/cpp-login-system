#include <iostream>
#include "../include/utils.h"

using namespace std;

int main() {
    int choice;
    while (true) {
        cout << "\n--- LOGIN SYSTEM MENU ---\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Reset Password\n";
        cout << "4. Delete Account\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: resetPassword(); break;
            case 4: deleteUser(); break;
            case 5: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid option.\n";
        }
    }
}
