#include "Lab.h"

Lab::Lab(string n, string f) : name(n), field(f) {}

string Lab::getName() const {
    return name;
}

string Lab::getField() const {
    return field;
}

string Lab::serialize() const {
    return name + "," + field;
}

Lab Lab::deserialize(const string& data) {
    size_t pos = data.find(',');
    string name = data.substr(0, pos);
    string field = data.substr(pos + 1);
    return Lab(name, field);
}
