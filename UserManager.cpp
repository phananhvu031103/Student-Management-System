#include "UserManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

UserManager::UserManager(string file) : filename(file), currentUser(nullptr) {
    loadFromFile();

    // Create default admin user if no users exist
    if (users.empty()) {
        User admin("admin", "admin");
        admin.setUserType('A');
        users.push_back(admin);
        cout << "Default admin user created (username: admin, password: admin)" << endl;
        saveToFile();
    }
}

UserManager::~UserManager() {
    // No dynamic allocations to clean up
}

bool UserManager::login(const string& username, const string& password) {
    for (auto& user : users) {
        if (user.getUserName() == username && user.getPassword() == password) {
            currentUser = &user;
            cout << "Login successful! Welcome " << username << "!" << endl;
            return true;
        }
    }

    cout << "Login failed. Invalid username or password." << endl;
    return false;
}

void UserManager::logout() {
    if (currentUser) {
        cout << "Logout successful. Goodbye " << currentUser->getUserName() << "!" << endl;
        currentUser = nullptr;
    }
}

User* UserManager::getCurrentUser() const {
    return currentUser;
}

bool UserManager::isUsernameAvailable(const string& username) const {
    for (const auto& user : users) {
        if (user.getUserName() == username) {
            return false;
        }
    }
    return true;
}

bool UserManager::registerUser(const string& username, const string& password, char userType) {
    // Check if username is available
    if (!isUsernameAvailable(username)) {
        cout << "Username already exists. Please choose another." << endl;
        return false;
    }

    // Check if valid user type
    if (userType != 'S' && userType != 'T' && userType != 'A') {
        cout << "Invalid user type. Use 'S' for Student, 'T' for Teacher, or 'A' for Admin." << endl;
        return false;
    }

    // Only allow admins to create teachers or other admins
    if ((userType == 'T' || userType == 'A') && (!currentUser || currentUser->getUserType() != 'A')) {
        cout << "Only administrators can create teacher or admin accounts." << endl;
        return false;
    }

    User newUser(username, password);
    newUser.setUserType(userType);
    users.push_back(newUser);

    cout << "User registered successfully!" << endl;
    saveToFile();
    return true;
}

bool UserManager::updateUser(const string& username, const string& newPassword) {
    // Only allow users to update their own password or admins to update any password
    if (!currentUser || (currentUser->getUserName() != username && currentUser->getUserType() != 'A')) {
        cout << "You don't have permission to update this user." << endl;
        return false;
    }

    for (auto& user : users) {
        if (user.getUserName() == username) {
            user.setPassword(newPassword);
            cout << "Password updated successfully!" << endl;
            saveToFile();
            return true;
        }
    }

    cout << "User not found." << endl;
    return false;
}

bool UserManager::deleteUser(const string& username) {
    // Only allow admins to delete users
    if (!currentUser || currentUser->getUserType() != 'A') {
        cout << "Only administrators can delete users." << endl;
        return false;
    }

    // Prevent deleting the current admin user
    if (currentUser->getUserName() == username) {
        cout << "Cannot delete the currently logged in user." << endl;
        return false;
    }

    auto it = find_if(users.begin(), users.end(), [&](const User& user) {
        return user.getUserName() == username;
    });

    if (it != users.end()) {
        users.erase(it);
        cout << "User deleted successfully!" << endl;
        saveToFile();
        return true;
    }

    cout << "User not found." << endl;
    return false;
}

void UserManager::listUsers() const {
    // Only allow admins to list all users
    if (!currentUser || currentUser->getUserType() != 'A') {
        cout << "Only administrators can list all users." << endl;
        return;
    }

    if (users.empty()) {
        cout << "No users in the system." << endl;
        return;
    }

    cout << "\n===== USER LIST =====" << endl;
    cout << "Username\tType" << endl;
    cout << "------------------------" << endl;

    for (const auto& user : users) {
        string type;
        switch (user.getUserType()) {
            case 'S': type = "Student"; break;
            case 'T': type = "Teacher"; break;
            case 'A': type = "Admin"; break;
            default: type = "Unknown"; break;
        }

        cout << user.getUserName() << "\t\t" << type << endl;
    }
}

bool UserManager::changeUserType(const string& username, char newType) {
    // Only allow admins to change user types
    if (!currentUser || currentUser->getUserType() != 'A') {
        cout << "Only administrators can change user types." << endl;
        return false;
    }

    // Check if valid user type
    if (newType != 'S' && newType != 'T' && newType != 'A') {
        cout << "Invalid user type. Use 'S' for Student, 'T' for Teacher, or 'A' for Admin." << endl;
        return false;
    }

    for (auto& user : users) {
        if (user.getUserName() == username) {
            user.setUserType(newType);
            cout << "User type updated successfully!" << endl;
            saveToFile();
            return true;
        }
    }

    cout << "User not found." << endl;
    return false;
}

void UserManager::saveToFile() const {
    ofstream outFile(filename);

    if (!outFile) {
        cerr << "Error: Unable to open file for writing!" << endl;
        return;
    }

    // Write number of users
    outFile << users.size() << endl;

    // Write user data
    for (const auto& user : users) {
        outFile << user.serialize() << endl;
    }

    outFile.close();
}

void UserManager::loadFromFile() {
    ifstream inFile(filename);

    if (!inFile) {
        cerr << "Warning: User file not found or unable to open. Starting with empty user database." << endl;
        return;
    }

    users.clear();

    int count;
    inFile >> count;
    inFile.ignore(); // Skip newline

    for (int i = 0; i < count; i++) {
        string line;
        getline(inFile, line);

        if (!line.empty()) {
            users.push_back(User::deserialize(line));
        }
    }

    inFile.close();
    cout << "Loaded " << users.size() << " user records from file." << endl;
}

bool UserManager::isAdmin() const {
    return currentUser && currentUser->getUserType() == 'A';
}

bool UserManager::isTeacher() const {
    return currentUser && currentUser->getUserType() == 'T';
}

bool UserManager::isStudent() const {
    return currentUser && currentUser->getUserType() == 'S';
}
