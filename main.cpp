#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdio>
#include <limits>
using namespace std;

struct Student
{
    int id;
    string name;
    int age;
    string department;
    float marks;
};

// Read one student record from a file
bool readRecord(string line, Student &s)
{
    string id, age, marks;
    stringstream ss(line);

    if (!getline(ss, id, '|') ||
        !getline(ss, s.name, '|') ||
        !getline(ss, age, '|') ||
        !getline(ss, s.department, '|') ||
        !getline(ss, marks))
        return false;

    try
    {
        s.id = stoi(id);
        s.age = stoi(age);
        s.marks = stof(marks);
    }
    catch (...)
    {
        return false;
    }

    return true;
}

// Add student
void addStudent()
{
    Student s;

    cout << "\nEnter Student ID: ";
    cin >> s.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file("students.txt", ios::app);

    if (!file)
    {
        cout << "File opening failed!\n";
        return;
    }

    file << s.id << "|" << s.name << "|"
         << s.age << "|" << s.department
         << "|" << s.marks << "\n";

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

// Display students
void displayStudents()
{
    ifstream file("students.txt");
    string line;
    Student s;
    bool found = false;

    while (getline(file, line))
    {
        if (readRecord(line, s))
        {
            found = true;

            cout << "\n----------------------\n";
            cout << "ID: " << s.id << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Department: " << s.department << endl;
            cout << "Marks: " << s.marks << endl;
        }
    }

    if (!found)
        cout << "\nNo student records found!\n";

    file.close();
}

// Search student
void searchStudent()
{
    int id;
    string line;
    Student s;
    bool found = false;

    cout << "Enter Student ID to search: ";
    cin >> id;

    ifstream file("students.txt");

    while (getline(file, line))
    {
        if (readRecord(line, s) && s.id == id)
        {
            cout << "\nStudent Found!\n";
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Department: " << s.department << endl;
            cout << "Marks: " << s.marks << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student Not Found!\n";

    file.close();
}

// Update student
void updateStudent()
{
    int id;
    string line;
    Student s;
    bool found = false;

    cout << "Enter Student ID to update: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line))
    {
        if (readRecord(line, s) && s.id == id)
        {
            found = true;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Department: ";
            getline(cin, s.department);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            temp << s.id << "|" << s.name << "|"
                 << s.age << "|" << s.department
                 << "|" << s.marks << "\n";
        }
        else
        {
            temp << line << "\n";
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

// Delete student
void deleteStudent()
{
    int id;
    string line;
    Student s;
    bool found = false;

    cout << "Enter Student ID to delete: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line))
    {
        if (readRecord(line, s) && s.id == id)
        {
            found = true;
        }
        else
        {
            temp << line << "\n";
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

// Main function
int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "Thank You! Exiting Program.\n";
                break;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
