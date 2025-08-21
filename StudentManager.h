#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include <string>
#include <vector>
#include "Student.h"
#include "Club.h"
#include "Lab.h"
using namespace std;
class StudentManager {
private:
    vector<Student*> students;
    string filename;
    vector<Club> availableClubs;
    vector<Lab> availableLabs;

    // Helper functions
    void updateStudentDetails(Student* student);
    void handleCreditScores(Student* student);
    void addCreditScoreToStudent(Student* student);
    void handleClubAndLab(Student* student);
    void handleClubSelection(Student* student);
    void handleLabSelection(Student* student);

public:
    StudentManager(string file);
    ~StudentManager();

    // Add student
    void addStudent(Student* student);

    // Add new undergraduate student
    void addUndergraduateStudent();

    // Add new postgraduate student
    void addPostgraduateStudent();

    // Display all students
    void displayAllStudents() const;

    // Search student by roll number
    void searchByRollNumber() const;

    // Search student by name
    void searchByName() const;

    // Sort students by marks
    void sortByMarks();

    // Sort students by name
    void sortByName();

    // Show topper student
    void showTopper() const;

    // Show average marks
    void showAverageMarks() const;

    // Update student
    void updateStudent();

    // Remove student
    void removeStudent();

    // Save to file
    void saveToFile() const;

    // Load from file
    void loadFromFile();
};

#endif // STUDENT_MANAGER_H
