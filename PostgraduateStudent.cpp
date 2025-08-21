#include "PostgraduateStudent.h"
#include <iostream>

PostgraduateStudent::PostgraduateStudent() : hasThesis(false) {}

PostgraduateStudent::PostgraduateStudent(string n, int roll, string c, float m, string spec, bool thesis)
    : Student(n, roll, c, m), specialization(spec), hasThesis(thesis) {}

string PostgraduateStudent::getSpecialization() const {
    return specialization;
}

bool PostgraduateStudent::getHasThesis() const {
    return hasThesis;
}

void PostgraduateStudent::setSpecialization(string spec) {
    specialization = spec;
}

void PostgraduateStudent::setHasThesis(bool thesis) {
    hasThesis = thesis;
}

void PostgraduateStudent::display() const {
    Student::display();
    cout << "Specialization: " << specialization << endl;
    cout << "Thesis: " << (hasThesis ? "Yes" : "No") << endl;
}

string PostgraduateStudent::getType() const {
    return "Postgraduate";
}

std::string PostgraduateStudent::serialize() const {
    return Student::serialize() + "," + specialization + "," + (hasThesis ? "1" : "0");
}

void PostgraduateStudent::deserialize(const string& data) {
    size_t pos1 = data.find_last_of(',');
    string tempData = data.substr(0, pos1);
    hasThesis = (data.substr(pos1 + 1) == "1");

    size_t pos2 = tempData.find_last_of(',');
    string baseData = tempData.substr(0, pos2);
    specialization = tempData.substr(pos2 + 1);

    Student::deserialize(baseData);
}
