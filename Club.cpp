#include "Club.h"

Club::Club(string n, string d) : name(n), description(d) {}

string Club::getName() const {
    return name;
}

string Club::getDescription() const {
    return description;
}

string Club::serialize() const {
    return name + "," + description;
}

Club Club::deserialize(const string& data) {
    size_t pos = data.find(',');
    string name = data.substr(0, pos);
    string desc = data.substr(pos + 1);
    return Club(name, desc);
}
