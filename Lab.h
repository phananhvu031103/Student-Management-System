#ifndef LAB_H
#define LAB_H

#include <string>
using namespace std;
class Lab {
private:
    string name;
    string field;

public:
    Lab(string n, string f);

    string getName() const;
    string getField() const;

    string serialize() const;
    static Lab deserialize(const string& data);
};

#endif // LAB_H
