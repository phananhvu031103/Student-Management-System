#ifndef CLUB_H
#define CLUB_H

#include <string>
using namespace std;
class Club {
private:
    string name;
    string description;

public:
    Club(string n, string d);

    string getName() const;
    string getDescription() const;

    string serialize() const;
    static Club deserialize(const string& data);
};

#endif // CLUB_H
