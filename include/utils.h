#ifndef UTILS_H
#define UTILS_H

#include <string>

// Encrypts a string using Caesar cipher
std::string encrypt(const std::string& password);

// Takes masked password input using _getch()
std::string getMaskedPassword();

// Checks if the given username exists in the users file
bool userExists(const std::string& username);

// Registers a new user and stores their data
void registerUser();

// Logs in a user by matching username and encrypted password
bool loginUser();

// Resets password after verifying the security question
void resetPassword();

// Deletes a user account and their profile file
void deleteUser();

#endif
