#include "RedBlackTree.h"
#include <cctype>
#include <iomanip>
#include <limits>

using namespace std;

bool isValidNationalID(const string& id)
{
    if (id.length() != 10)
    {
        return false;
    }

    for (char const& c : id)
    {
        if (isdigit(c) == 0)
        {
            return false;
        }
    }
    return true;
}

bool isValidStudentID(const string& id)
{
    if (id.length() != 7)
    {
        return false;
    }

    for (char const& c : id)
    {
        if (isdigit(c) == 0)
        {
            return false;
        }
    }
    return true;
}

bool isValidGPA(const string& gpa_str)
{
    if (gpa_str.empty())
    {
        return false;
    }

    int decimal_points = 0;
    for (char const& c : gpa_str)
    {
        if (c == '.')
        {
            decimal_points++;
        }
        else if (isdigit(c) == 0)
        {
            return false;
        }
    }

    if (decimal_points > 1)
    {
        return false;
    }

    try
    {
        double gpa = stod(gpa_str);
        if (gpa >= 0.0 && gpa <= 20.0)
        {
            return true;
        }
    }
    catch (const std::invalid_argument& ia)
    {
        return false;
    }
    catch (const std::out_of_range& oor)
    {
        return false;
    }

    return false;
}

bool isAllLetters(const string& str)
{
    for (char const& c : str)
    {
        if (isalpha(c) == 0)
        {
            return false;
        }
    }
    return true;
}

bool isValidName(const string& name)
{
    return !name.empty() && isAllLetters(name);
}

void printMenu()
{
    cout << "\n+------------------------------------+\n";
    cout << "|   University Record System Menu    |\n";
    cout << "+------------------------------------+\n";
    cout << "| 1. List All Students               |\n";
    cout << "| 2. Register New Student            |\n";
    cout << "| 3. Find Student by ID              |\n";
    cout << "| 4. Find Student with Best GPA      |\n";
    cout << "| 5. Find Students by Minimum GPA    |\n";
    cout << "| 6. Find/Manage Suspended Students  |\n";
    cout << "| 7. Change Student Information      |\n";
    cout << "| 8. Delete a Student                |\n";
    cout << "| 0. Save and Exit                   |\n";
    cout << "+------------------------------------+\n";
    cout << "Enter your choice: ";
}

int main()
{
    RedBlackTree studentTree;
    studentTree.loadFromFile("database.csv");

    string input;
    while (true)
    {
        printMenu();
        cin >> input;

        if (input == "0")
        {
            studentTree.saveToFile("database.csv");
            cout << "Database saved. Exiting program. Goodbye!\n";
            break;
        }

        bool is_empty = studentTree.isEmpty();

        if (is_empty && input != "2" && input != "0")
        {
            cout << "\nError: The student list is empty. Please register a student first.\n";
            cout << "\nPress Enter to return to the menu...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            continue;
        }

        if (input == "1")
        {
            cout << "\n--- Full Student List ---\n";
            vector<Student> allStudents = studentTree.getAllStudents();
            cout << "Total students registered: " << allStudents.size() << endl
                 << endl;
            cout << left << setw(15) << "NAME" << setw(15) << "FAMILY" << setw(15) << "NATIONAL ID" << setw(15) << "STUDENT ID" << setw(10) << "GPA" << endl;
            cout << string(70, '-') << endl;

            for (const auto& s : allStudents)
            {
                cout << left << setw(15) << s.name << setw(15) << s.family << setw(15) << s.nationalID << setw(15) << s.studentID << setw(10) << fixed << setprecision(2) << s.gpa << endl;
            }
        }
        else if (input == "2")
        {
            cout << "\n--- Register New Student ---\n";
            cout << "Please provide the following details. (Type 'back' at any time to cancel)\n";

            Student newStudent;
            string tempInput;
            bool cancelled = false;

            while (true)
            {
                cout << "Enter Name: ";
                cin >> tempInput;

                if (tempInput == "back")
                {
                    cancelled = true;
                    break;
                }

                if (isValidName(tempInput))
                {
                    newStudent.name = tempInput;
                    break;
                }
                cout << "Invalid name. Must contain only letters. Please try again.\n";
            }

            if (cancelled)
            {
                continue;
            }

            while (true)
            {
                cout << "Enter Family Name: ";
                cin >> tempInput;

                if (tempInput == "back")
                {
                    cancelled = true;
                    break;
                }

                if (isValidName(tempInput))
                {
                    newStudent.family = tempInput;
                    break;
                }
                cout << "Invalid family name. Must contain only letters. Please try again.\n";
            }

            if (cancelled)
            {
                continue;
            }

            while (true)
            {
                cout << "Enter 10-digit National ID: ";
                cin >> tempInput;

                if (tempInput == "back")
                {
                    cancelled = true;
                    break;
                }

                if (isValidNationalID(tempInput))
                {
                    long long nid = stoll(tempInput);

                    if (studentTree.isNationalIDUnique(nid))
                    {
                        newStudent.nationalID = nid;
                        break;
                    }
                    else
                    {
                        cout << "Error: This National ID already exists in the database.\n";
                    }
                }
                else
                {
                    cout << "Invalid format. Must be 10 digits.\n";
                }
            }

            if (cancelled)
            {
                continue;
            }

            while (true)
            {
                cout << "Enter GPA: ";
                cin >> tempInput;

                if (tempInput == "back")
                {
                    cancelled = true;
                    break;
                }

                if (isValidGPA(tempInput))
                {
                    newStudent.gpa = stod(tempInput);
                    break;
                }
                cout << "Invalid GPA. Must be a number between 0.00 and 20.00. Please try again.\n";
            }

            if (cancelled)
            {
                continue;
            }

            newStudent.studentID = studentTree.findSmallestAvailableStudentID();
            studentTree.insert(newStudent);
            cout << "\nStudent registered successfully!\nAssigned Student ID: " << newStudent.studentID << endl;
            studentTree.saveToFile("database.csv");
            cout << "Database updated." << endl;
        }
        else if (input == "3")
        {
            cout << "\n--- Find Student by ID ---\n";

            while (true)
            {
                cout << "Enter the 7-digit Student ID to find (or 'back'): ";
                cin >> input;

                if (input == "back")
                {
                    break;
                }

                if (isValidStudentID(input))
                {
                    Student* found = studentTree.find(stoi(input));
                    if (found)
                    {
                        cout << "\nStudent Found:\n";
                        cout << "  Name: " << found->name << " " << found->family << endl;
                        cout << "  National ID: " << found->nationalID << endl;
                        cout << "  Student ID: " << found->studentID << endl;
                        cout << "  GPA: " << fixed << setprecision(2) << found->gpa << endl;
                    }
                    else
                    {
                        cout << "FAILED => NOT FOUND\n";
                    }
                    break;
                }
                else
                {
                    cout << "Invalid Student ID format. Please try again.\n";
                }
            }
        }
        else if (input == "4")
        {
            cout << "\n--- Student(s) with Best GPA ---\n";
            vector<Student> bestStudents = studentTree.findBestGPAStudents();
            cout << "Found " << bestStudents.size() << " student(s) with the top GPA.\n\n";
            cout << left << setw(15) << "NAME" << setw(15) << "FAMILY" << setw(15) << "STUDENT ID" << setw(10) << "GPA" << endl;
            cout << string(55, '-') << endl;

            for (const auto& s : bestStudents)
            {
                cout << left << setw(15) << s.name << setw(15) << s.family << setw(15) << s.studentID << setw(10) << fixed << setprecision(2) << s.gpa << endl;
            }
        }
        else if (input == "5")
        {
            cout << "\n--- Find Students by Minimum GPA ---\n";

            while (true)
            {
                cout << "Enter the minimum GPA to search for (or 'back'): ";
                cin >> input;

                if (input == "back")
                {
                    break;
                }

                if (isValidGPA(input))
                {
                    vector<Student> found = studentTree.findGE(stod(input));
                    cout << "\nFound " << found.size() << " student(s) meeting the criteria.\n";

                    if (!found.empty())
                    {
                        cout << left << setw(25) << "NAME" << setw(15) << "STUDENT ID" << setw(10) << "GPA" << endl;
                        cout << string(50, '-') << endl;

                        for (const auto& s : found)
                        {
                            cout << left << setw(25) << (s.name + " " + s.family) << setw(15) << s.studentID << setw(10) << fixed << setprecision(2) << s.gpa << endl;
                        }
                    }
                    break;
                }
                else
                {
                    cout << "Invalid GPA. Must be a number between 0.00 and 20.00. Please try again.\n";
                }
            }
        }
        else if (input == "6")
        {
            cout << "\n--- Suspended Students (GPA < 12.0) ---\n";
            vector<int> ids = studentTree.findSuspendedStudentIDs();
            cout << "Found " << ids.size() << " suspended student(s).\n";

            if (!ids.empty())
            {
                cout << left << setw(25) << "NAME" << setw(15) << "STUDENT ID" << setw(10) << "GPA" << endl;
                cout << string(50, '-') << endl;

                for (int id : ids)
                {
                    Student* s = studentTree.find(id);

                    if (s)
                    {
                        cout << left << setw(25) << (s->name + " " + s->family) << setw(15) << s->studentID << setw(10) << fixed << setprecision(2) << s->gpa << endl;
                    }
                }

                while (true)
                {
                    cout << "\nDo you wish to delete all of them? (yes/no): ";
                    cin >> input;

                    if (input == "yes")
                    {
                        for (int id : ids)
                        {
                            studentTree.deleteNode(id);
                        }

                        cout << "All suspended students have been deleted.\n";
                        studentTree.saveToFile("database.csv");
                        cout << "Database updated." << endl;
                        break;
                    }
                    else if (input == "no")
                    {
                        cout << "No students were deleted.\n";
                        break;
                    }
                    else
                    {
                        cout << "Invalid input. Please enter 'yes' or 'no'.\n";
                    }
                }
            }
        }
        else if (input == "7")
        {
            cout << "\n--- Change Student Information ---\n";
            bool changeAnotherStudent = true;

            while (changeAnotherStudent)
            {
                Student* student = nullptr;

                while (true)
                {
                    cout << "Enter the 7-digit Student ID to change (or 'back'): ";
                    cin >> input;

                    if (input == "back")
                    {
                        break;
                    }

                    if (isValidStudentID(input))
                    {
                        student = studentTree.find(stoi(input));

                        if (student)
                        {
                            break;
                        }
                        else
                        {
                            cout << "FAILED => NOT FOUND\n";
                        }
                    }
                    else
                    {
                        cout << "Invalid Student ID format. Please try again.\n";
                    }
                }

                if (input == "back")
                {
                    break;
                }

                bool changeAnotherAttr = true;

                while (changeAnotherAttr)
                {
                    string attr, newValue;
                    cout << "\nEditing: " << student->name << " " << student->family << endl;

                    while (true)
                    {
                        cout << "Which attribute? (NAME, FAMILY, ID, GPA): ";
                        cin >> attr;
                        string upperAttr = attr;

                        for (char& c : upperAttr)
                        {
                            c = toupper(c);
                        }

                        if (upperAttr == "NAME" || upperAttr == "FAMILY" || upperAttr == "ID" || upperAttr == "GPA")
                        {
                            break;
                        }
                        else
                        {
                            cout << "Invalid attribute. Please try again.\n";
                        }
                    }

                    while (true)
                    {
                        cout << "Enter the new value: ";
                        cin >> newValue;
                        bool isValid = false;
                        string upperAttr = attr;

                        for (char& c : upperAttr)
                        {
                            c = toupper(c);
                        }

                        if (upperAttr == "NAME" || upperAttr == "FAMILY")
                        {
                            isValid = isValidName(newValue);
                        }
                        else if (upperAttr == "GPA")
                        {
                            isValid = isValidGPA(newValue);
                        }
                        else if (upperAttr == "ID")
                        {
                            isValid = isValidNationalID(newValue) && studentTree.isNationalIDUnique(stoll(newValue));
                        }

                        if (isValid)
                        {
                            studentTree.changeStudentInfo(student->studentID, attr, newValue);
                            cout << "SUCCESS => Information updated.\n";
                            studentTree.saveToFile("database.csv");
                            cout << "Database updated." << endl;
                            break;
                        }
                        else
                        {
                            cout << "FAILED => The new value is invalid or already exists. Please try again.\n";
                        }
                    }

                    while (true)
                    {
                        cout << "\nChange another attribute for this student? (yes/no): ";
                        cin >> input;

                        if (input == "yes" || input == "no")
                        {
                            break;
                        }
                        else
                        {
                            cout << "Invalid input. Please enter 'yes' or 'no'.\n";
                        }
                    }

                    if (input == "no")
                    {
                        changeAnotherAttr = false;
                    }
                }

                while (true)
                {
                    cout << "\nChange another student's information? (yes/no): ";
                    cin >> input;

                    if (input == "yes" || input == "no")
                    {
                        break;
                    }
                    else
                    {
                        cout << "Invalid input. Please enter 'yes' or 'no'.\n";
                    }
                }

                if (input == "no")
                {
                    changeAnotherStudent = false;
                }
            }
        }
        else if (input == "8")
        {
            cout << "\n--- Delete a Student ---\n";
            Student* student = nullptr;

            while (true)
            {
                cout << "Enter the 7-digit Student ID to delete (or 'back'): ";
                cin >> input;

                if (input == "back")
                {
                    break;
                }

                if (isValidStudentID(input))
                {
                    student = studentTree.find(stoi(input));

                    if (student)
                    {
                        break;
                    }
                    else
                    {
                        cout << "FAILED => NOT FOUND\n";
                    }
                }
                else
                {
                    cout << "Invalid Student ID format. Please try again.\n";
                }
            }

            if (input != "back")
            {
                cout << "Found: " << student->name << " " << student->family << " (ID: " << student->studentID << ")\n";

                while (true)
                {
                    cout << "Are you sure you want to delete this student? (yes/no): ";
                    string confirm;
                    cin >> confirm;

                    if (confirm == "yes")
                    {
                        studentTree.deleteNode(student->studentID);
                        cout << "SUCCESS => Student has been deleted.\n";
                        studentTree.saveToFile("database.csv");
                        cout << "Database updated." << endl;
                        break;
                    }
                    else if (confirm == "no")
                    {
                        cout << "Deletion cancelled.\n";
                        break;
                    }
                    else
                    {
                        cout << "Invalid input. Please enter 'yes' or 'no'.\n";
                    }
                }
            }
        }
        else
        {
            cout << "Invalid choice. Please try again.\n";
        }

        if (input != "back")
        {
            cout << "\nPress Enter to return to the menu...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
    return 0;
}