#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
#include <cstdio>
#include <vector>
#include <filesystem>
#include "../include/utils.h"

using namespace std;
namespace fs = std::filesystem;

const string USER_FILE = "data/users.txt";

// Encrypt password with simple Caesar cipher (+2)
string encrypt(const string& password) {
    string enc = password;
    for (char &c : enc) c += 2;
    return enc;
}

// Masked password input
string getMaskedPassword() {
    string password;
    char ch;
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        } else {
            password += ch;
            cout << '*';
        }
    }
    cout << endl;
    return password;
}

// Check if user exists
bool userExists(const string& username) {
    ifstream file(USER_FILE);
    string user, pass, ans;
    while (file >> user >> pass >> ans) {
        if (user == username) return true;
    }
    return false;
}

// Register a new user
void registerUser() {
    string username, password, email, age, sec_ans;

    cout << "Enter new username: ";
    cin >> username;

    if (userExists(username)) {
        cout << "Username already exists.\n";
        return;
    }

    cout << "Enter password: ";
    password = getMaskedPassword();

    cout << "Enter email: ";
    cin >> email;

    cout << "Enter age: ";
    cin >> age;

    cout << "Security Question - Your pet's name: ";
    cin >> sec_ans;

    // Ensure data directory exists
    fs::create_directory("data");

    // Save credentials
    ofstream ulist(USER_FILE, ios::app);
    ulist << username << " " << encrypt(password) << " " << encrypt(sec_ans) << endl;

    // Save user profile
    ofstream profile("data/" + username + ".txt");
    profile << "Username: " << username << endl;
    profile << "Password: " << encrypt(password) << endl;
    profile << "Email: " << email << endl;
    profile << "Age: " << age << endl;
    profile << "LoginAttempts: 0" << endl;

    cout << "Registration successful.\n";
}

// Login function
bool loginUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    password = getMaskedPassword();

    string encPass = encrypt(password);
    ifstream file(USER_FILE);
    string user, pass, ans;
    bool found = false;

    while (file >> user >> pass >> ans) {
        if (user == username && pass == encPass) {
            found = true;
            cout << "Login successful!\n";

            // Update login attempt count
            string path = "data/" + username + ".txt";
            ifstream infile(path);
            vector<string> lines;
            string line;

            while (getline(infile, line)) {
                if (line.find("LoginAttempts: ") != string::npos) {
                    int attempts = stoi(line.substr(15)) + 1;
                    line = "LoginAttempts: " + to_string(attempts);
                }
                lines.push_back(line);
            }
            infile.close();

            ofstream outfile(path);
            for (const string& l : lines) {
                outfile << l << '\n';
            }

            break;
        }
    }

    if (!found) {
        cout << "Login failed.\n";
    }

    return found;
}

// Reset password after security question
void resetPassword() {
    string username, answer, newpass;
    cout << "Enter username: ";
    cin >> username;

    ifstream file(USER_FILE);
    ofstream temp("data/temp.txt");
    bool found = false;
    string user, pass, ans;

    while (file >> user >> pass >> ans) {
        if (user == username) {
            cout << "Security Question - Your pet's name: ";
            cin >> answer;
            if (encrypt(answer) == ans) {
                cout << "Enter new password: ";
                newpass = getMaskedPassword();
                pass = encrypt(newpass);
                found = true;
                cout << "Password reset successful.\n";
            } else {
                cout << "Incorrect answer.\n";
            }
        }
        temp << user << " " << pass << " " << ans << endl;
    }

    file.close();
    temp.close();
    remove(USER_FILE.c_str());
    rename("data/temp.txt", USER_FILE.c_str());
}

// Delete user account
void deleteUser() {
    string username;
    cout << "Enter username to delete: ";
    cin >> username;

    ifstream file(USER_FILE);
    ofstream temp("data/temp.txt");
    bool deleted = false;

    string user, pass, ans;
    while (file >> user >> pass >> ans) {
        if (user == username) {
            deleted = true;
            continue;
        }
        temp << user << " " << pass << " " << ans << endl;
    }

    file.close();
    temp.close();
    remove(USER_FILE.c_str());
    rename("data/temp.txt", USER_FILE.c_str());

    string filepath = "data/" + username + ".txt";
    if (deleted && remove(filepath.c_str()) == 0)
        cout << "User deleted.\n";
    else
        cout << "User not found.\n";
}
