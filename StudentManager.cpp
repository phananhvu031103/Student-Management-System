#include "StudentManager.h"
#include "UndergraduateStudent.h"
#include "PostgraduateStudent.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

StudentManager::StudentManager(string file) : filename(file) {
    // Initialize some default clubs and labs
    availableClubs = {
        Club("Coding Club", "Programming and software development"),
        Club("Robotics Club", "Building and programming robots"),
        Club("Debate Club", "Public speaking and debate"),
        Club("Photography Club", "Photography and visual arts")
    };

    availableLabs = {
        Lab("Computer Science Lab", "Computer Science and AI"),
        Lab("Physics Lab", "Physical Sciences"),
        Lab("Chemistry Lab", "Chemical Sciences"),
        Lab("Electronics Lab", "Electronic Engineering")
    };

    loadFromFile();
}

StudentManager::~StudentManager() {
    for (auto student : students) {
        delete student;
    }
}

// Add student
void StudentManager::addStudent(Student* student) {
    students.push_back(student);
}

// Add new undergraduate student
void StudentManager::addUndergraduateStudent() {
    string name, course;
    int rollNumber, semester;
    float marks;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter name: ";
    getline(cin, name);

    cout << "Enter roll number: ";
    cin >> rollNumber;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter course: ";
    getline(cin, course);

    cout << "Enter marks: ";
    cin >> marks;

    cout << "Enter semester: ";
    cin >> semester;

    auto student = new UndergraduateStudent(name, rollNumber, course, marks, semester);

    // Add credit scores, club, and lab
    handleCreditScores(student);
    handleClubAndLab(student);

    students.push_back(student);
    cout << "Undergraduate student added successfully!" << endl;
}

// Add new postgraduate student
void StudentManager::addPostgraduateStudent() {
    string name, course, specialization;
    int rollNumber;
    float marks;
    char hasThesisChoice;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter name: ";
    getline(cin, name);

    cout << "Enter roll number: ";
    cin >> rollNumber;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter course: ";
    getline(cin, course);

    cout << "Enter marks: ";
    cin >> marks;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter specialization: ";
    getline(cin, specialization);

    cout << "Has thesis? (Y/N): ";
    cin >> hasThesisChoice;
    bool hasThesis = (hasThesisChoice == 'Y' || hasThesisChoice == 'y');

    auto student = new PostgraduateStudent(name, rollNumber, course, marks, specialization, hasThesis);

    // Add credit scores, club, and lab
    handleCreditScores(student);
    handleClubAndLab(student);

    students.push_back(student);
    cout << "Postgraduate student added successfully!" << endl;
}

// Display all students
void StudentManager::displayAllStudents() const {
    if (students.empty()) {
        cout << "No students to display!" << endl;
        return;
    }

    for (int i = 0; i < students.size(); i++) {
        cout << "\nStudent " << (i + 1) << ":" << endl;
        students[i]->display();
    }
}

// Search student by roll number
void StudentManager::searchByRollNumber() const {
    int roll;
    cout << "Enter roll number to search: ";
    cin >> roll;

    bool found = false;
    for (const auto& student : students) {
        if (student->getRollNumber() == roll) {
            student->display();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student with roll number " << roll << " not found!" << endl;
    }
}

// Search student by name
void StudentManager::searchByName() const {
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter name to search: ";
    getline(cin, name);

    bool found = false;
    for (const auto& student : students) {
        if (student->getName() == name) {
            student->display();
            found = true;
        }
    }

    if (!found) {
        cout << "No students with name " << name << " found!" << endl;
    }
}

// Sort students by marks
void StudentManager::sortByMarks() {
    sort(students.begin(), students.end(), [](const Student* a, const Student* b) {
        return a->getMarks() > b->getMarks();
    });

    cout << "Students sorted by marks (highest to lowest)." << endl;
}

// Sort students by name
void StudentManager::sortByName() {
    sort(students.begin(), students.end(), [](const Student* a, const Student* b) {
        return a->getName() < b->getName();
    });

    cout << "Students sorted by name (alphabetically)." << endl;
}

// Show topper student
void StudentManager::showTopper() const {
    if (students.empty()) {
        cout << "No students in the system!" << endl;
        return;
    }

    Student* topper = students[0];
    for (const auto& student : students) {
        if (student->getMarks() > topper->getMarks()) {
            topper = student;
        }
    }

    cout << "\nTopper Student:" << endl;
    topper->display();
}

// Show average marks
void StudentManager::showAverageMarks() const {
    if (students.empty()) {
        cout << "No students in the system!" << endl;
        return;
    }

    float totalMarks = 0.0f;
    for (const auto& student : students) {
        totalMarks += student->getMarks();
    }

    float average = totalMarks / students.size();
    cout << "Average marks: " << fixed << setprecision(2) << average << endl;
}

// Update student
void StudentManager::updateStudent() {
    int roll;
    cout << "Enter roll number of student to update: ";
    cin >> roll;

    for (auto& student : students) {
        if (student->getRollNumber() == roll) {
            updateStudentDetails(student);
            // Continuing from where the first file left off...

            return;
        }
    }

    cout << "Student with roll number " << roll << " not found!" << endl;
}

// Remove student
void StudentManager::removeStudent() {
    int roll;
    cout << "Enter roll number of student to remove: ";
    cin >> roll;

    for (auto it = students.begin(); it != students.end(); ++it) {
        if ((*it)->getRollNumber() == roll) {
            delete *it;
            students.erase(it);
            cout << "Student removed successfully!" << endl;
            return;
        }
    }

    cout << "Student with roll number " << roll << " not found!" << endl;
}

// Save to file
void StudentManager::saveToFile() const {
    // Mở file ở chế độ append (ios::app) để không xóa dữ liệu cũ
    ofstream outFile(filename);

    if (!outFile) {
        cerr << "Error: Unable to open file for writing!" << endl;
        return;
    }

    // Ghi số lượng sinh viên (nếu cần thiết, có thể lưu ở đầu file)
    outFile << students.size() << endl;

    // Ghi thông tin sinh viên
    for (const auto& student : students) {
        outFile << student->getType() << "," << student->serialize() << endl;
    }

    outFile.close();
    cout << "Student records saved to file." << endl;
}

// Load from file
void StudentManager::loadFromFile() {
    ifstream inFile(filename);

    if (!inFile) {
        cerr << "Warning: File not found or unable to open. Starting with empty database." << endl;
        return;
    }

    // Clear existing students
    for (auto student : students) {
        delete student;
    }
    students.clear();

    int count;
    inFile >> count;
    inFile.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++) {
        string line;
        getline(inFile, line);

        size_t pos = line.find(',');
        string type = line.substr(0, pos);
        string data = line.substr(pos + 1);

        Student* student = nullptr;

        if (type == "Undergraduate") {
            student = new UndergraduateStudent();
        } else if (type == "Postgraduate") {
            student = new PostgraduateStudent();
        } else {
            student = new Student();
        }

        student->deserialize(data);
        students.push_back(student);
    }

    inFile.close();
    cout << "Loaded " << students.size() << " student records from file." << endl;
}

// Helper functions
void StudentManager::updateStudentDetails(Student* student) {
    int choice;
    cout << "\nCurrent Student Details:" << endl;
    student->display();

    cout << "\nWhat would you like to update?" << endl;
    cout << "1. Name" << endl;
    cout << "2. Course" << endl;
    cout << "3. Marks" << endl;
    cout << "4. Add Credit Score" << endl;
    cout << "5. Join/Change Club" << endl;
    cout << "6. Join/Change Lab" << endl;

    if (dynamic_cast<UndergraduateStudent*>(student)) {
        cout << "7. Semester" << endl;
    } else if (dynamic_cast<PostgraduateStudent*>(student)) {
        cout << "7. Specialization" << endl;
        cout << "8. Thesis Status" << endl;
    }

    cout << "0. Back to Main Menu" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string newStr;
    switch (choice) {
        case 1:
            cout << "Enter new name: ";
            getline(cin, newStr);
            student->setName(newStr);
            break;
        case 2:
            cout << "Enter new course: ";
            getline(cin, newStr);
            student->setCourse(newStr);
            break;
        case 3:
            float newMarks;
            cout << "Enter new marks: ";
            cin >> newMarks;
            student->setMarks(newMarks);
            break;
        case 4:
            addCreditScoreToStudent(student);
            break;
        case 5:
            handleClubSelection(student);
            break;
        case 6:
            handleLabSelection(student);
            break;
        case 7:
            if (auto* ugStudent = dynamic_cast<UndergraduateStudent*>(student)) {
                int newSemester;
                cout << "Enter new semester: ";
                cin >> newSemester;
                ugStudent->setSemester(newSemester);
            } else if (auto* pgStudent = dynamic_cast<PostgraduateStudent*>(student)) {
                cout << "Enter new specialization: ";
                getline(cin, newStr);
                pgStudent->setSpecialization(newStr);
            }
            break;
        case 8:
            if (auto* pgStudent = dynamic_cast<PostgraduateStudent*>(student)) {
                char hasThesisChoice;
                cout << "Has thesis? (Y/N): ";
                cin >> hasThesisChoice;
                pgStudent->setHasThesis(hasThesisChoice == 'Y' || hasThesisChoice == 'y');
            }
            break;
        case 0:
            return;
        default:
            cout << "Invalid choice!" << endl;
    }
}

void StudentManager::handleCreditScores(Student* student) {
    int numScores;
    cout << "How many credit scores would you like to add? ";
    cin >> numScores; 

    for (int i = 0; i < numScores; i++) {
        addCreditScoreToStudent(student);
    }
}

void StudentManager::addCreditScoreToStudent(Student* student) {
    int score;
    cout << "Enter credit score (2-6, excluding 5): ";
    cin >> score;

    try {
        CreditScore creditScore(score);
        student->addCreditScore(creditScore);
        cout << "Credit score added successfully!" << endl;
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void StudentManager::handleClubAndLab(Student* student) {
    char joinClubChoice, joinLabChoice;

    cout << "Would you like to join a club? (Y/N): ";
    cin >> joinClubChoice;

    if (joinClubChoice == 'Y' || joinClubChoice == 'y') {
        handleClubSelection(student);
    }

    cout << "Would you like to join a lab? (Y/N): ";
    cin >> joinLabChoice;

    if (joinLabChoice == 'Y' || joinLabChoice == 'y') {
        handleLabSelection(student);
    }
}

void StudentManager::handleClubSelection(Student* student) {
    cout << "\nAvailable Clubs:" << endl;
    for (int i = 0; i < availableClubs.size(); i++) {
        cout << i + 1 << ". " << availableClubs[i].getName()
             << " - " << availableClubs[i].getDescription() << endl;
    }

    int clubChoice;
    cout << "Enter your choice (0 to cancel): ";
    cin >> clubChoice;

    if (clubChoice > 0 && clubChoice <= availableClubs.size()) {
        Club* newClub = new Club(availableClubs[clubChoice - 1]);
        student->joinClub(newClub);
        cout << "Successfully joined " << newClub->getName() << "!" << endl;
    } else if (clubChoice != 0) {
        cout << "Invalid club choice!" << endl;
    }
}

void StudentManager::handleLabSelection(Student* student) {
    cout << "\nAvailable Labs:" << endl;
    for (int i = 0; i < availableLabs.size(); i++) {
        cout << i + 1 << ". " << availableLabs[i].getName()
             << " - " << availableLabs[i].getField() << endl;
    }

    int labChoice;
    cout << "Enter your choice (0 to cancel): ";
    cin >> labChoice;

    if (labChoice > 0 && labChoice <= availableLabs.size()) {
        Lab* newLab = new Lab(availableLabs[labChoice - 1]);
        student->joinLab(newLab);
        cout << "Successfully joined " << newLab->getName() << "!" << endl;
    } else if (labChoice != 0) {
        cout << "Invalid lab choice!" << endl;
    }
}
