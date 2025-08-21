#include "Student.h"
#include "Club.h"
#include "Lab.h"
#include <iostream>
#include <sstream>

Student::Student() : rollNumber(0), marks(0.0f), club(nullptr), lab(nullptr) {}

Student::Student(string n, int roll, string c, float m)
    : name(n), rollNumber(roll), course(c), marks(m), club(nullptr), lab(nullptr) {}

Student::~Student() {
    delete club;
    delete lab;
}

// Getters
string Student::getName() const { return name; }
int Student::getRollNumber() const { return rollNumber; }
string Student::getCourse() const { return course; }
float Student::getMarks() const { return marks; }

// Setters
void Student::setName(std::string n) { name = n; }
void Student::setRollNumber(int r) { rollNumber = r; }
void Student::setCourse(std::string c) { course = c; }
void Student::setMarks(float m) { marks = m; }

// Credit Score Management
void Student::addCreditScore(const CreditScore& score) {
    creditScores.push_back(score);
}

float Student::getTotalCreditScore() const {
    float total = 0.0f;
    for (const auto& score : creditScores) {
        total += score.getScore();
    }

    // Add bonus points for club and lab participation
    if (club) total += 6.0f;
    if (lab) total += 6.0f;

    return total;
}

bool Student::isTotalScoreOver50() const {
    return getTotalCreditScore() > 50.0f;
}

// Club and Lab Management
void Student::joinClub(Club* c) {
    if (club) delete club;
    club = c;
}

void Student::joinLab(Lab* l) {
    if (lab) delete lab;
    lab = l;
}

Club* Student::getClub() const { return club; }
Lab* Student::getLab() const { return lab; }

// Virtual functions
void Student::display() const {
    cout << "===============================================" << endl;
    cout << "Name: " << name << endl;
    cout << "Roll Number: " << rollNumber << endl;
    cout << "Course: " << course << endl;
    cout << "Marks: " << marks << endl;
    cout << "Type: " << getType() << endl;

    float totalScore = getTotalCreditScore();
    cout << "Total Credit Score: " << totalScore << " ("
         << (isTotalScoreOver50() ? "Over 50" : "Under 50") << ")" << endl;

    cout << "Club: " << (club ? club->getName() : "None") << endl;
    cout << "Lab: " << (lab ? lab->getName() : "None") << endl;
}

string Student::getType() const {
    return "Student";
}

// Serialization for file I/O
string Student::serialize() const {
    string data = name + "," + to_string(rollNumber) + "," + course + "," + to_string(marks);

    // Add credit score count and data
    data += "," + to_string(creditScores.size());
    for (const auto& score : creditScores) {
        data += "," + score.serialize();
    }

    // Add club and lab info
    data += "," + (club ? "1," + club->serialize() : "0");
    data += "," + (lab ? "1," + lab->serialize() : "0");

    return data;
}

void Student::deserialize(const string& data) {
    stringstream ss(data);
    string item;
    vector<string> tokens;

    while (getline(ss, item, ',')) {
        tokens.push_back(item);
    }

    if (tokens.size() < 4) return; // Basic validation

    name = tokens[0];
    rollNumber = stoi(tokens[1]);
    course = tokens[2];
    marks = stof(tokens[3]);

    // Process credit scores
    int scoreCount = stoi(tokens[4]);
    int currentIndex = 5;

    creditScores.clear();
    for (int i = 0; i < scoreCount; i++) {
        string scoreData = tokens[currentIndex] + "," + tokens[currentIndex + 1];
        creditScores.push_back(CreditScore::deserialize(scoreData));
        currentIndex += 2;
    }

    // Process club
    bool hasClub = (tokens[currentIndex] == "1");
    currentIndex++;

    if (hasClub) {
        string clubData = tokens[currentIndex] + "," + tokens[currentIndex + 1];
        club = new Club(Club::deserialize(clubData));
        currentIndex += 2;
    } else {
        club = nullptr;
        currentIndex++;
    }

    // Process lab
    bool hasLab = (tokens[currentIndex] == "1");
    currentIndex++;

    if (hasLab) {
        string labData = tokens[currentIndex] + "," + tokens[currentIndex + 1];
        lab = new Lab(Lab::deserialize(labData));
    } else {
        lab = nullptr;
    }
}
