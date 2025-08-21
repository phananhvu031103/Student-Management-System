#include "User.h"

User::User() : userType('S') {}

User::User(string u, string p) : username(u), password(p), userType('S') {}

string User::getUserName() const {
    return username;
}

string User::getPassword() const {
    return password;
}

char User::getUserType() const {
    return userType;
}

void User::setUserName(string u) {
    username = u;
}

void User::setPassword(string p) {
    password = p;
}

void User::setUserType(char u) {
    userType = u;
}

// Serialization for file I/O
string User::serialize() const {
    return username + "," + password + "," + userType;
}

User User::deserialize(const string& data) {
    size_t pos1 = data.find(',');
    string username = data.substr(0, pos1);

    string restData = data.substr(pos1 + 1);
    size_t pos2 = restData.find(',');
    string password = restData.substr(0, pos2);
    char userType = restData.substr(pos2 + 1)[0];

    User user(username, password);
    user.setUserType(userType);
    return user;
}
