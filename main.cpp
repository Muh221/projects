/* ================================================================================
   ADAMA SCIENCE AND TECHNOLOGY UNIVERSITY
   DEPARTMENT OF ENGINEERING
   COURSE: INTRODUCTION TO COMPUTING (1104)
   C++ PROJECT
===================================================================================
       |   GROUP MEMBERS    |             |   ID NUMBER    |         |  SECTION   |
===================================================================================
       | MUHABA HASSEN      |             | UGR/40236/18   |         | Section 37 |
       | ABENEZER ENDALE    |             | UGR/38830/18   |         | Section 37 |
       | KIDIST YOHANNES    |             | UGR/39985/18   |         | Section 38 |
       | DANIEL DESTA       |             | UGR/39224/18   |         | Section 37 |
       | FISTUM ABEBE       |             | UGR/39466/18   |         | Section 37 |
===================================================================================
   SUBMITTED TO INSTRUCTOR Bushira Ali
===================================================================================
   SUBMITTED DATE MAY 8/2026
===================================================================================
   LANGUAGE       : C++
===================================================================================*/
/* PURPOSE:
This program manages student exam results. It stores student
details information, uses a 2D array for marks, calculates averages using
pointers, finds the top student, updates student information,
and saves data to file.

==========================================================
PSEUDOCODE:
==========================================================

START

Create array of Student
Set count = 0

Load data from file
Show welcome message

Repeat until user exits:

    Show menu
    Get user choice

    If choice 1:
        Add new student with unique ID

    If choice 2:
        Display all students

    If choice 3:
        Calculate averages

    If choice 4:
        Find top student

    If choice 5:
        Update student marks

    If choice 6:
        Update student name

    If choice 7:
        Save data and exit

    Pause after each operation

END

==========================================================
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

/*
==========================================================
        WELCOME TO EXAM RESULT PROCESSING SYSTEM
==========================================================
*/

// Structure used to store one student's full information
struct Student {
    int id;
    string name;
    float marks[6];
};
//=========================
// Function declarations
//=========================
void welcome();
void menu();
void line();
void pause();

void addStudent(Student st[], int &count);
void displayStudents(Student st[], int count);
void calculateAverage(Student st[], int count);
void topStudent(Student st[], int count);
void updateMarks(Student st[], int count);
void updateName(Student st[], int count);

void saveFile(Student st[], int count);
void loadFile(Student st[], int &count);

// =============================
int main() {
    Student st[100];   // array that can store up to 100 students
    int count = 0;
    int choice;

    loadFile(st, count);
    welcome();

    do {
        menu();

        cout << "Enter choice: ";
        cin >> choice;

        // Input validation for menu choice
        while (cin.fail()) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> choice;
        }

        switch (choice) {
            case 1:
                addStudent(st, count);
                pause();
                break;

            case 2:
                displayStudents(st, count);
                pause();
                break;

            case 3:
                calculateAverage(st, count);
                pause();
                break;

            case 4:
                topStudent(st, count);
                pause();
                break;


            case 5:
                updateMarks(st, count);
                pause();
                break;

            case 6:
                updateName(st, count);
                pause();
                break;

            case 7:
                saveFile(st, count);
                cout << "\nSaved successfully. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
                pause();
        }

    } while (choice != 7);

    return 0;
}
/*============================
 Displays system introduction
==============================*/
void welcome() {
    cout << "=========================================================\n";
    cout << "        EXAM RESULT PROCESSING SYSTEM\n";
    cout << "=========================================================\n";
    cout << "Welcome! This system helps you manage student results.\n";
    cout << "You can add students, update marks, update names,\n";
    cout << "calculate averages, and find the top-performing student.\n";
    cout << "=========================================================\n";
}
/*======================
Displays main menu
========================*/
void menu() {
    cout << "\n--------------- MENU ---------------\n";
    cout << "1. Add New Student\n";
    cout << "2. Display Students\n";
    cout << "3. Calculate Averages\n";
    cout << "4. Top Student\n";
    cout << "5. Update Student Marks\n";
    cout << "6. Update Student Name\n";
    cout << "7. Save and Exit\n";
    cout << "------------------------------------\n";
}

void line() {
    cout << "------------------------------------\n";
}

// Used to stop screen until user presses key
void pause() {
    cout << "\nPress Any Key to continue...";
    cin.ignore();
    cin.get();
}

// Function to add one student and ensure ID is unique
void addStudent(Student st[], int &count) {
    line();
    cout << "ADD NEW STUDENT\n";
    line();

    bool unique;//CREAT A BOOLEAN VARIEABLE

    do {
        unique = true;

        cout << "Enter ID: ";
        //This code is called input validation
       // Did the user enter a valid number?
        while (!(cin >> st[count].id)) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        // Checking duplicate ID
        for (int i = 0; i < count; i++) {
            if (st[i].id == st[count].id) {
                cout << "This ID already exists! Enter unique ID.\n";
                unique = false;
                break;
            }
        }

    } while (!unique);

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, st[count].name);

    cout << "\nEnter marks (0 - 100 only)\n";

    string subjects[6] = {
        "FUNDAMENTAL PROGRAMMING",
        "APPLIED MATHEMATICS II",
        "BASIC WRITING SKILL",
        "TECHNICAL DRAWING",
        "EMERGING TECHNOLOGY",
        "CIVIC AND ETHICAL EDUCATION"
    };
//====================================================
    // Input marks for six subjects with validation
    for (int i = 0; i < 6; i++) {
        cout << subjects[i] << ": ";

        while (!(cin >> st[count].marks[i]) || st[count].marks[i] < 0 || st[count].marks[i] > 100) {
            cout << "Invalid! Enter mark (0-100): ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    count++;
    cout << "\nStudent added successfully!\n";
}

// Display all saved students
void displayStudents(Student st[], int count) {
    if (count == 0) {
        cout << "No students.\n";
        return;
    }

    string subjects[6] = {
        "FUNDAMENTAL PROGRAMMING",
        "APPLIED MATHEMATICS II",
        "BASIC WRITING SKILL",
        "TECHNICAL DRAWING",
        "EMERGING TECHNOLOGY",
        "CIVIC AND ETHICAL EDUCATION"
    };

    line();
    cout << "STUDENT LIST\n";
    line();

    for (int i = 0; i < count; i++) {
        cout << "ID: " << st[i].id << endl;
        cout << "Name: " << st[i].name << endl;

        for (int j = 0; j < 6; j++) {
            cout << subjects[j] << ": " << st[i].marks[j] << endl;
        }

        line();
    }
}


// Calculates each student average and class average using pointers
void calculateAverage(Student st[], int count) {
    if (count == 0) {
        cout << "No data.\n";
        return;
    }

    float classTotal = 0;

    for (int i = 0; i < count; i++) {
        float sum = 0;

        for (int j = 0; j < 6; j++) {
            float *ptr = &st[i].marks[j];
            sum += *ptr;
        }

        float avg = sum / 6;
        classTotal += avg;

        cout << st[i].name << " Average: " << avg << endl;
    }

    cout << "\nClass Average: " << classTotal / count << endl;
}

// Finds student with highest average
void topStudent(Student st[], int count) {
    if (count == 0) {
        cout << "No data.\n";
        return;
    }

    float highestAvg = 0;
    int index = 0;

    for (int i = 0; i < count; i++) {
        float sum = 0;

        for (int j = 0; j < 6; j++) {
            sum += st[i].marks[j];
        }

        float avg = sum / 6;

        if (avg > highestAvg) {
            highestAvg = avg;
            index = i;
        }
    }

    line();
    cout << "TOP STUDENT\n";
    line();

    cout << "Name: " << st[index].name << endl;
    cout << "Average: " << highestAvg << endl;
}

// Updates all marks of a selected student by ID
void updateMarks(Student st[], int count) {
    int id;
    bool found = false;

    cout << "Enter Student ID: ";
    cin >> id;

    string subjects[6] = {
        "FUNDAMENTAL PROGRAMMING",
        "APPLIED MATHEMATICS II",
        "BASIC WRITING SKILL",
        "TECHNICAL DRAWING",
        "EMERGING TECHNOLOGY",
        "CIVIC AND ETHICAL EDUCATION"
    };

    for (int i = 0; i < count; i++) {
        if (st[i].id == id) {

            cout << "Updating marks for: " << st[i].name << endl;

            for (int j = 0; j < 6; j++) {
                cout << subjects[j] << ": ";

                while (!(cin >> st[i].marks[j]) || st[i].marks[j] < 0 || st[i].marks[j] > 100) {
                    cout << "Invalid! Enter 0-100: ";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }

            cout << "Marks updated successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found!\n";
    }
}

// Updates only student name using ID search
void updateName(Student st[], int count) {
    int id;
    bool found = false;

    cout << "Enter Student ID: ";
    cin >> id;
    cin.ignore();

    for (int i = 0; i < count; i++) {
        if (st[i].id == id) {
            cout << "Current Name: " << st[i].name << endl;
            cout << "Enter New Name: ";
            getline(cin, st[i].name);

            cout << "Name updated successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found!\n";
    }
}

// Saves all student data into text file with professional formatting
void saveFile(Student st[], int count) {
    ofstream file("results.txt");

    string subjects[6] = {
        "FUNDAMENTAL PROGRAMMING",
        "APPLIED MATHEMATICS II",
        "BASIC WRITING SKILL",
        "TECHNICAL DRAWING",
        "EMERGING TECHNOLOGY",
        "CIVIC AND ETHICAL EDUCATION"
    };

    for (int i = 0; i < count; i++) {
        file << "=================================" << endl;
        file << "Student " << (i + 1) << endl;
        file << "ID   : " << st[i].id << endl;
        file << "Name : " << st[i].name << endl;
        file << "-------------------------------" << endl;

        for (int j = 0; j < 6; j++) {
            file << left << setw(28) << subjects[j] << ": " << st[i].marks[j] << endl;
        }

        file << "=================================" << endl;
    }

    file.close();
}

// Starts program with empty data if file is not loaded
void loadFile(Student st[], int &count) {
    count = 0;
}

