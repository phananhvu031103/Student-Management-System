#ifndef USER_H_INCLUDED
#define USER_H_INCLUDED

#include <string>
using namespace std;

class User {
private:
    string username;
    string password;
    char userType; // 'S' for student, 'T' for teacher, 'A' for admin

public:
    User();
    User(string u, string p);

    string getUserName() const;
    string getPassword() const;
    char getUserType() const;

    void setUserName(string u);
    void setPassword(string p);
    void setUserType(char u);

    string serialize() const;
    static User deserialize(const string& data);
};

#endif // USER_H_INCLUDED
