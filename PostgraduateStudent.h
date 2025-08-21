#ifndef POSTGRADUATE_STUDENT_H
#define POSTGRADUATE_STUDENT_H

#include "Student.h"
using namespace std;
class PostgraduateStudent : public Student {
private:
    std::string specialization;
    bool hasThesis;

public:
    PostgraduateStudent();
    PostgraduateStudent(string n, int roll, string c, float m, string spec, bool thesis);

    string getSpecialization() const;
    bool getHasThesis() const;

    void setSpecialization(string spec);
    void setHasThesis(bool thesis);

    void display() const override;
    string getType() const override;

    string serialize() const override;
    void deserialize(const string& data) override;
};

#endif // POSTGRADUATE_STUDENT_H
