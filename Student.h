#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
#include "CreditScore.h"
using namespace std;
// Forward declarations
class Club;
class Lab;

class Student {
protected:
    string name;
    int rollNumber;
    string course;
    float marks;
    vector<CreditScore> creditScores;
    Club* club;
    Lab* lab;

public:
    Student();
    Student(string n, int roll, string c, float m);
    virtual ~Student();

    // Getters
    string getName() const;
    int getRollNumber() const;
    string getCourse() const;
    float getMarks() const;

    // Setters
    void setName(std::string n);
    void setRollNumber(int r);
    void setCourse(std::string c);
    void setMarks(float m);

    // Credit Score Management
    void addCreditScore(const CreditScore& score);
    float getTotalCreditScore() const;
    bool isTotalScoreOver50() const;

    // Club and Lab Management
    void joinClub(Club* c);
    void joinLab(Lab* l);
    Club* getClub() const;
    Lab* getLab() const;

    // Virtual functions
    virtual void display() const;
    virtual string getType() const;

    // Serialization for file I/O
    virtual string serialize() const;
    virtual void deserialize(const string& data);

};

#endif // STUDENT_H
