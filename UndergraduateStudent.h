#ifndef UNDERGRADUATE_STUDENT_H
#define UNDERGRADUATE_STUDENT_H

#include "Student.h"
using namespace std;
class UndergraduateStudent : public Student {
private:
    int semester;

public:
    UndergraduateStudent();
    UndergraduateStudent(string n, int roll, string c, float m, int sem);

    int getSemester() const;
    void setSemester(int sem);

    void display() const override;
    string getType() const override;

    string serialize() const override;
    void deserialize(const string& data) override;
};

#endif // UNDERGRADUATE_STUDENT_H
