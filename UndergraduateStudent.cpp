#include "UndergraduateStudent.h"
#include <iostream>

UndergraduateStudent::UndergraduateStudent() : semester(0) {}

UndergraduateStudent::UndergraduateStudent(string n, int roll, string c, float m, int sem)
    : Student(n, roll, c, m), semester(sem) {}

int UndergraduateStudent::getSemester() const {
    return semester;
}

void UndergraduateStudent::setSemester(int sem) {
    semester = sem;
}

void UndergraduateStudent::display() const {
    Student::display();
    cout << "Semester: " << semester << endl;
}

string UndergraduateStudent::getType() const {
    return "Undergraduate";
}

string UndergraduateStudent::serialize() const {
    return Student::serialize() + "," + to_string(semester);
}

void UndergraduateStudent::deserialize(const string& data) {
    size_t pos = data.find_last_of(',');
    string baseData = data.substr(0, pos);
    Student::deserialize(baseData);
    semester = stoi(data.substr(pos + 1));
}
