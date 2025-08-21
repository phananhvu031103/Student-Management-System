#include "StudentManager.h"
#include "UserManager.h"
#include <iostream>
#include <limits>

using namespace std;

void displayStudentMenu(StudentManager& manager);
void displayTeacherMenu(StudentManager& manager);
void displayAdminMenu(StudentManager& manager, UserManager& userManager);

// Main function
int main() {
    StudentManager manager("student_records.txt");
    UserManager userManager("user_records.txt");
    string username, password;
    int choice;

    // Initial login loop
    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register as Student" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter username: ";
                getline(cin, username);
                cout << "Enter password: ";
                getline(cin, password);

                if (userManager.login(username, password)) {
                    // Show appropriate menu based on user type
                    if (userManager.isAdmin()) {
                        displayAdminMenu(manager, userManager);
                    } else if (userManager.isTeacher()) {
                        displayTeacherMenu(manager);
                    } else if (userManager.isStudent()) {
                        displayStudentMenu(manager);
                    }
                    userManager.logout();
                }
                break;
            }
            case 2: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter desired username: ";
                getline(cin, username);
                cout << "Enter desired password: ";
                getline(cin, password);

                userManager.registerUser(username, password, 'S');
                break;
            }
            case 0:
                cout << "Thank you for using Student Management System!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);

    return 0;
}

void displayStudentMenu(StudentManager& manager) {
    int choice;

    do {
        cout << "\n===== STUDENT MENU =====" << endl;
        cout << "1. View All Students" << endl;
        cout << "2. Search Student by Roll Number" << endl;
        cout << "3. Search Student by Name" << endl;
        cout << "4. Show Topper Student" << endl;
        cout << "5. Show Average Marks" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manager.displayAllStudents();
                break;
            case 2:
                manager.searchByRollNumber();
                break;
            case 3:
                manager.searchByName();
                break;
            case 4:
                manager.showTopper();
                break;
            case 5:
                manager.showAverageMarks();
                break;
            case 0:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);
}

void displayTeacherMenu(StudentManager& manager) {
    int choice;

    do {
        cout << "\n===== TEACHER MENU =====" << endl;
        cout << "1.  Add Undergraduate Student" << endl;
        cout << "2.  Add Postgraduate Student" << endl;
        cout << "3.  Display All Students" << endl;
        cout << "4.  Search Student by Roll Number" << endl;
        cout << "5.  Search Student by Name" << endl;
        cout << "6.  Sort Students by Marks" << endl;
        cout << "7.  Sort Students by Name" << endl;
        cout << "8.  Show Topper Student" << endl;
        cout << "9.  Show Average Marks" << endl;
        cout << "10. Update Student" << endl;
        cout << "11. Remove Student" << endl;
        cout << "12. Save to File" << endl;
        cout << "13. Load from File" << endl;
        cout << "0.  Logout" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manager.addUndergraduateStudent();
                break;
            case 2:
                manager.addPostgraduateStudent();
                break;
            case 3:
                manager.displayAllStudents();
                break;
            case 4:
                manager.searchByRollNumber();
                break;
            case 5:
                manager.searchByName();
                break;
            case 6:
                manager.sortByMarks();
                break;
            case 7:
                manager.sortByName();
                break;
            case 8:
                manager.showTopper();
                break;
            case 9:
                manager.showAverageMarks();
                break;
            case 10:
                manager.updateStudent();
                break;
            case 11:    
                manager.removeStudent();
                break;
            case 12:
                manager.saveToFile();
                break;
            case 16:
                manager.loadFromFile();
                break;
            case 0:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);
}

void displayAdminMenu(StudentManager& manager, UserManager& userManager) {
    int choice;
    string username, password;
    char userType;

    do {
        cout << "\n===== ADMIN MENU =====" << endl;
        cout << "1.  Manage Students" << endl;
        cout << "2.  List All Users" << endl;
        cout << "3.  Add New User" << endl;
        cout << "4.  Update User Password" << endl;
        cout << "5.  Change User Type" << endl;
        cout << "6.  Delete User" << endl;
        cout << "0.  Logout" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                // Show teacher menu for student management
                displayTeacherMenu(manager);
                break;
            }
            case 2: {
                userManager.listUsers();
                break;
            }
            case 3: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter new username: ";
                getline(cin, username);
                cout << "Enter password: ";
                getline(cin, password);
                cout << "Enter user type (S-Student, T-Teacher, A-Admin): ";
                cin >> userType;

                userManager.registerUser(username, password, userType);
                break;
            }
            case 4: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter username to update: ";
                getline(cin, username);
                cout << "Enter new password: ";
                getline(cin, password);

                userManager.updateUser(username, password);
                break;
            }
            case 5: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter username to change type: ";
                getline(cin, username);
                cout << "Enter new user type (S-Student, T-Teacher, A-Admin): ";
                cin >> userType;

                userManager.changeUserType(username, userType);
                break;
            }
            case 6: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter username to delete: ";
                getline(cin, username);

                userManager.deleteUser(username);
                break;
            }
            case 0:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);
}
