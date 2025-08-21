#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <vector>
#include "User.h"
using namespace std;

class UserManager {
private:
    vector<User> users;
    string filename;
    User* currentUser;

    // Helper methods
    bool isUsernameAvailable(const string& username) const;

public:
    UserManager(string file);
    ~UserManager();

    // User authentication
    bool login(const string& username, const string& password);
    void logout();
    User* getCurrentUser() const;

    // User management
    bool registerUser(const string& username, const string& password, char userType);
    bool updateUser(const string& username, const string& newPassword);
    bool deleteUser(const string& username);
    void listUsers() const;

    // Admin operations
    bool changeUserType(const string& username, char newType);

    // File operations
    void saveToFile() const;
    void loadFromFile();

    // Access control
    bool isAdmin() const;
    bool isTeacher() const;
    bool isStudent() const;
};

#endif // USER_MANAGER_H
