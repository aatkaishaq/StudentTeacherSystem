
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// global variables for students
int* StudentID = nullptr;
char** StudentName = nullptr;
float* StudentMarks = nullptr;
int StudentCount = 0;
int StudentCapacity = 0;
// global variables for teachers
int* TeacherID = nullptr;
char** TeacherName = nullptr;
char** TeacherSubject = nullptr;
int TeacherCount = 0;
int TeacherCapacity = 0;

// helping functions
void copyStr(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

void copyStrN(char* dest, const char* src, int n) {
    
    for (int i = 0; i < n; ++i) dest[i] = src[i];
    dest[n] = '\0';
}

void swapInt(int &a, int &b) { int t = a; a = b; b = t; }
void swapFloat(float &a, float &b) { float t = a; a = b; b = t; }
void swapStrPtr(char* &a, char* &b) { char* t = a; a = b; b = t; }


bool equalString(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return true;
}


void allocateStudentMemory(int initialsize = 5) {
    StudentCapacity = initialsize;
    StudentCount = 0;
    StudentID = new int[StudentCapacity];
    StudentName = new char*[StudentCapacity];
    StudentMarks = new float[StudentCapacity];
    for (int i = 0; i < StudentCapacity; ++i) {
        StudentName[i] = new char[100];       // reserve space for names
        StudentName[i][0] = '\0';
        StudentMarks[i] = 0.0f;
        StudentID[i] = 0;
    }
}

void allocateTeacherMemory(int initialsize = 5) {
    TeacherCapacity = initialsize;
    TeacherCount = 0;
    TeacherID = new int[TeacherCapacity];
    TeacherName = new char*[TeacherCapacity];
    TeacherSubject = new char*[TeacherCapacity];
    for (int i = 0; i < TeacherCapacity; ++i) {
        TeacherName[i] = new char[100];
        TeacherSubject[i] = new char[100];
        TeacherName[i][0] = '\0';
        TeacherSubject[i][0] = '\0';
        TeacherID[i] = 0;
    }
}

void resizeStudentArray() {
    int newCapacity = (StudentCapacity == 0) ? 5 : StudentCapacity * 2;
    int* newID = new int[newCapacity];
    char** newName = new char*[newCapacity];
    float* newMarks = new float[newCapacity];

    for (int i = 0; i < newCapacity; ++i) {
        newName[i] = new char[100];
        if (i < StudentCount) {
            copyStr(newName[i], StudentName[i]);
            newID[i] = StudentID[i];
            newMarks[i] = StudentMarks[i];
        } else {
            newName[i][0] = '\0';
            newID[i] = 0;
            newMarks[i] = 0.0f;
        }
    }

    // free old
    for (int i = 0; i < StudentCapacity; ++i) delete[] StudentName[i];
    delete[] StudentName;
    delete[] StudentID;
    delete[] StudentMarks;

    StudentID = newID;
    StudentName = newName;
    StudentMarks = newMarks;
    StudentCapacity = newCapacity;
}

void resizeTeacherArray() {
    int newCapacity = (TeacherCapacity == 0) ? 5 : TeacherCapacity * 2;
    int* newID = new int[newCapacity];
    char** newTName = new char*[newCapacity];
    char** newTSub = new char*[newCapacity];

    for (int i = 0; i < newCapacity; ++i) {
        newTName[i] = new char[100];
        newTSub[i] = new char[100];
        if (i < TeacherCount) {
            newID[i] = TeacherID[i];
            copyStr(newTName[i], TeacherName[i]);
            copyStr(newTSub[i], TeacherSubject[i]);
        } else {
            newID[i] = 0;
            newTName[i][0] = '\0';
            newTSub[i][0] = '\0';
        }
    }

    for (int i = 0; i < TeacherCapacity; ++i) {
        delete[] TeacherName[i];
        delete[] TeacherSubject[i];
    }
    delete[] TeacherName;
    delete[] TeacherSubject;
    delete[] TeacherID;

    TeacherID = newID;
    TeacherName = newTName;
    TeacherSubject = newTSub;
    TeacherCapacity = newCapacity;
}

void FreeAllArrays() {
    // students
    if (StudentName != nullptr) {
        for (int i = 0; i < StudentCapacity; ++i) delete[] StudentName[i];
        delete[] StudentName;
        delete[] StudentID;
        delete[] StudentMarks;
    }
    // teachers
    if (TeacherName != nullptr) {
        for (int i = 0; i < TeacherCapacity; ++i) {
            delete[] TeacherName[i];
            delete[] TeacherSubject[i];
        }
        delete[] TeacherName;
        delete[] TeacherSubject;
        delete[] TeacherID;
    }
    StudentCount = StudentCapacity = 0;
    TeacherCount = TeacherCapacity = 0;
}


void add() {
    if (StudentCount == StudentCapacity) {
        cout << "Student array full, resizing...\n";
        resizeStudentArray();
    }

    cout << "Enter Student ID: ";
    cin >> StudentID[StudentCount];
    cin.ignore(); // clear newline
    cout << "Enter Student Name: ";
    string temp; getline(cin, temp);

    copyStr(StudentName[StudentCount], temp.c_str());
    cout << "Enter Marks (number): ";
    cin >> StudentMarks[StudentCount];
    StudentCount++;
    cout << "Student Added!\n";
}

void dispID() {
    int id; cout << "Enter ID: "; cin >> id;
    bool found = false;
    for (int i = 0; i < StudentCount; ++i) {
        if (StudentID[i] == id) {
            cout << "ID: " << StudentID[i] << "\nName: " << StudentName[i] << "\nMarks: " << StudentMarks[i] << endl;
            found = true; break;
        }
    }
    if (!found) cout << "Not found!\n";
}

void dispAll() {
    if (StudentCount == 0) { cout << "No students!\n"; return; }
    for (int i = 0; i < StudentCount; ++i) {
        cout << "\n";
        cout << "ID: " << StudentID[i] << "\nName: " << StudentName[i] << "\nMarks: " << StudentMarks[i] << endl;
    }
}

void searchName() {
    cout << "Enter name: "; cin.ignore(); string temp; getline(cin, temp);
    bool found = false;
    for (int i = 0; i < StudentCount; ++i) {
        int j = 0;
        while (temp[j] != '\0' && temp[j] == StudentName[i][j]) j++;
        if (temp[j] == '\0' && StudentName[i][j] == '\0') {
            cout << "ID: " << StudentID[i] << "\nName: " << StudentName[i] << "\nMarks: " << StudentMarks[i] << endl;
            found = true; break;
        }
    }
    if (!found) cout << "Not found!\n";
}

void update() {
    int id; cout << "Enter ID to update: "; cin >> id;
    bool found = false;
    for (int i = 0; i < StudentCount; ++i) {
        if (StudentID[i] == id) {
            found = true;
            cin.ignore();
            cout << "Enter new name: ";
            string temp; getline(cin, temp);
            // replace
            copyStr(StudentName[i], temp.c_str());
            cout << "Enter new marks: ";
            cin >> StudentMarks[i];
            cout << "Updated!\n";
            break;
        }
    }
    if (!found) cout << "Not found!\n";
}

void deleteStu() {
    int id; cout << "Enter ID to delete: "; cin >> id;
    bool found = false;
    for (int i = 0; i < StudentCount; ++i) {
        if (StudentID[i] == id) {
            found = true;
            // shift left
            for (int j = i; j < StudentCount - 1; ++j) {
                StudentID[j] = StudentID[j+1];
                copyStr(StudentName[j], StudentName[j+1]);
                StudentMarks[j] = StudentMarks[j+1];
            }
            StudentCount--;
            cout << "Deleted!\n";
            break;
        }
    }
    if (!found) cout << "Not found!\n";
}

void sortName() {
    for (int i = 0; i < StudentCount - 1; ++i) {
        for (int j = 0; j < StudentCount - i - 1; ++j) {
            int k = 0;
            while (StudentName[j][k] != '\0' && StudentName[j+1][k] != '\0' && StudentName[j][k] == StudentName[j+1][k]) k++;
            
            bool doSwap = false;
            if (StudentName[j][k] == '\0' && StudentName[j+1][k] != '\0') doSwap = false;
            else if (StudentName[j+1][k] == '\0' && StudentName[j][k] != '\0') doSwap = true;
            else if (StudentName[j][k] > StudentName[j+1][k]) doSwap = true;
            if (doSwap) {
                swapInt(StudentID[j], StudentID[j+1]);
                swapStrPtr(StudentName[j], StudentName[j+1]);
                swapFloat(StudentMarks[j], StudentMarks[j+1]);
            }
        }
    }
    cout << "Students sorted by name!\n";
}

void sortMarks() {
    for (int i = 0; i < StudentCount - 1; ++i) {
        for (int j = 0; j < StudentCount - i - 1; ++j) {
            if (StudentMarks[j] > StudentMarks[j+1]) {
                swapInt(StudentID[j], StudentID[j+1]);
                swapStrPtr(StudentName[j], StudentName[j+1]);
                swapFloat(StudentMarks[j], StudentMarks[j+1]);
            }
        }
    }
    cout << "Students sorted by marks!\n";
}

void textIO_students() {
    int opt; cout << "1.Save 2.Load : "; cin >> opt;
    if (opt == 1) {
        ofstream out("students.txt");
        out << StudentCount << endl;
        for (int i = 0; i < StudentCount; ++i) {
            out << StudentID[i] << endl;
            out << StudentName[i] << endl;
            out << StudentMarks[i] << endl;
        }
        out.close();
        cout << "Students saved to students.txt\n";
    } else if (opt == 2) {
        ifstream in("students.txt");
        if (!in) { cout << "File not found\n"; return; }
        in >> StudentCount; in.ignore();
        for (int i = 0; i < StudentCount; ++i) {
            in >> StudentID[i]; in.ignore();
            string temp; getline(in, temp);
            copyStr(StudentName[i], temp.c_str());
            in >> StudentMarks[i]; in.ignore();
        }
        in.close();
        cout << "Students loaded from students.txt\n";
    } else cout << "Invalid\n";
}

void writeStudentsInBinary() {
    ofstream out("Students.bin", ios::binary);
    out.write((char*)&StudentCount, sizeof(StudentCount));
    for (int i = 0; i < StudentCount; ++i) {
        out.write((char*)&StudentID[i], sizeof(StudentID[i]));
        int len = 0; while (StudentName[i][len] != '\0') len++;
        out.write((char*)&len, sizeof(len));
        out.write(StudentName[i], len);
        out.write((char*)&StudentMarks[i], sizeof(StudentMarks[i]));
    }
    out.close();
    cout << "Students written to Students.bin\n";
}

void readStudentsFromBinary() {
    ifstream in("Students.bin", ios::binary);
    if (!in) { cout << "Students.bin not found\n"; return; }
    in.read((char*)&StudentCount, sizeof(StudentCount));
    if (StudentCount > StudentCapacity) {
        while (StudentCapacity < StudentCount) resizeStudentArray();
    }
    for (int i = 0; i < StudentCount; ++i) {
        in.read((char*)&StudentID[i], sizeof(StudentID[i]));
        int len = 0;
        in.read((char*)&len, sizeof(len));
        in.read(StudentName[i], len);
        StudentName[i][len] = '\0';
        in.read((char*)&StudentMarks[i], sizeof(StudentMarks[i]));
    }
    in.close();
    cout << "Students read from Students.bin\n";
}

// ----------------------- TEACHER FUNCTIONS ------------------------
void addTeachers() {
    if (TeacherCount == TeacherCapacity) {
        cout << "Teacher array full, resizing...\n";
        resizeTeacherArray();
    }

    cout << "Enter Teacher ID: ";
    cin >> TeacherID[TeacherCount];
    cin.ignore();
    cout << "Enter Teacher Name: ";
    string tname; getline(cin, tname);
    copyStr(TeacherName[TeacherCount], tname.c_str());
    cout << "Enter Teacher Subject: ";
    string tsub; getline(cin, tsub);
    copyStr(TeacherSubject[TeacherCount], tsub.c_str());
    TeacherCount++;
    cout << "Teacher Added Successfully!\n";
}

void displayTeacherByID() {
    int id; cout << "Enter ID: "; cin >> id;
    bool found = false;
    for (int i = 0; i < TeacherCount; ++i) {
        if (TeacherID[i] == id) {
            cout << "ID: " << TeacherID[i] << "\nName: " << TeacherName[i] << "\nSubject: " << TeacherSubject[i] << endl;
            found = true; break;
        }
    }
    if (!found) cout << "Teacher Not Found!\n";
}

void displayAllTeachers() {
    if (TeacherCount == 0) { cout << "No Teachers Found.\n"; return; }
    for (int i = 0; i < TeacherCount; ++i) {
        cout << "------------------\n";
        cout << "ID: " << TeacherID[i] << "\nName: " << TeacherName[i] << "\nSubject: " << TeacherSubject[i] << endl;
    }
}

int searchTeacherByID(int id) {
    for (int i = 0; i < TeacherCount; ++i) if (TeacherID[i] == id) return i;
    return -1;
}

int searchTeacherByName(const char* name) {
    for (int i = 0; i < TeacherCount; ++i)
        if (equalString(TeacherName[i], name)) return i;
    return -1;
}

void updateTeacher() {
    int id; cout << "Enter ID to Update: "; cin >> id; cin.ignore();
    int index = searchTeacherByID(id);
    if (index == -1) { cout << "Teacher Not Found!\n"; return; }
    cout << "Enter new Name: "; string n; getline(cin, n);
    cout << "Enter new Subject: "; string s; getline(cin, s);
    copyStr(TeacherName[index], n.c_str());
    copyStr(TeacherSubject[index], s.c_str());
    cout << "Teacher Updated Successfully!\n";
}

void deleteTeacher() {
    int id; cout << "Enter ID to Delete: "; cin >> id;
    int index = searchTeacherByID(id);
    if (index == -1) { cout << "Teacher Not Found!\n"; return; }
    for (int i = index; i < TeacherCount - 1; ++i) {
        TeacherID[i] = TeacherID[i+1];
        copyStr(TeacherName[i], TeacherName[i+1]);
        copyStr(TeacherSubject[i], TeacherSubject[i+1]);
    }
    TeacherCount--;
    cout << "Teacher Deleted!\n";
}

void sortTeachersByName() {
    for (int i = 0; i < TeacherCount - 1; ++i) {
        for (int j = 0; j < TeacherCount - i - 1; ++j) {
            int k = 0;
            bool swapNeeded = false;
            while (TeacherName[j][k] != '\0' && TeacherName[j+1][k] != '\0') {
                if (TeacherName[j][k] > TeacherName[j+1][k]) { swapNeeded = true; break; }
                if (TeacherName[j][k] < TeacherName[j+1][k]) break;
                k++;
            }
            if (swapNeeded) {
                swapInt(TeacherID[j], TeacherID[j+1]);
                char tmp[100];
                copyStr(tmp, TeacherName[j]);
                copyStr(TeacherName[j], TeacherName[j+1]);
                copyStr(TeacherName[j+1], tmp);
                copyStr(tmp, TeacherSubject[j]);
                copyStr(TeacherSubject[j], TeacherSubject[j+1]);
                copyStr(TeacherSubject[j+1], tmp);
            }
        }
    }
    cout << "Teachers Sorted by Name!\n";
}

void listTeachersBySubject() {
    cin.ignore();
    cout << "Enter Subject: "; string sub; getline(cin, sub);
    bool found = false;
    for (int i = 0; i < TeacherCount; ++i) {
        if (equalString(TeacherSubject[i], sub.c_str())) {
            cout << "ID: " << TeacherID[i] << " | Name: " << TeacherName[i] << endl;
            found = true;
        }
    }
    if (!found) cout << "No Teachers Found for this Subject.\n";
}

void teachersTextIO() {
    int opt; cout << "1.Save 2.Load : "; cin >> opt;
    if (opt == 1) {
        ofstream out("teachers.txt");
        out << TeacherCount << endl;
        for (int i = 0; i < TeacherCount; ++i) {
            out << TeacherID[i] << endl;
            out << TeacherName[i] << endl;
            out << TeacherSubject[i] << endl;
        }
        out.close(); cout << "Saved to teachers.txt\n";
    } else if (opt == 2) {
        ifstream in("teachers.txt"); if (!in) { cout << "File not found\n"; return; }
        in >> TeacherCount; in.ignore();
        for (int i = 0; i < TeacherCount; ++i) {
            in >> TeacherID[i]; in.ignore();
            string tn; getline(in, tn); copyStr(TeacherName[i], tn.c_str());
            string ts; getline(in, ts); copyStr(TeacherSubject[i], ts.c_str());
        }
        in.close(); cout << "Loaded teachers.txt\n";
    } else cout << "Invalid\n";
}

void writeTeachersInBinary() {
    ofstream out("Teachers.bin", ios::binary);
    out.write((char*)&TeacherCount, sizeof(TeacherCount));
    for (int i = 0; i < TeacherCount; ++i) {
        out.write((char*)&TeacherID[i], sizeof(TeacherID[i]));
        int len = 0; while (TeacherName[i][len] != '\0') len++;
        out.write((char*)&len, sizeof(len));
        out.write(TeacherName[i], len);
        int slen = 0; while (TeacherSubject[i][slen] != '\0') slen++;
        out.write((char*)&slen, sizeof(slen));
        out.write(TeacherSubject[i], slen);
    }
    out.close();
    cout << "Teachers written to Teachers.bin\n";
}

void ReadTeachersFromBinary() {
    ifstream in("Teachers.bin", ios::binary);
    if (!in) { cout << "Teachers.bin not found\n"; return; }
    in.read((char*)&TeacherCount, sizeof(TeacherCount));
    if (TeacherCount > TeacherCapacity) {
        while (TeacherCapacity < TeacherCount) resizeTeacherArray();
    }
    for (int i = 0; i < TeacherCount; ++i) {
        in.read((char*)&TeacherID[i], sizeof(TeacherID[i]));
        int len = 0; in.read((char*)&len, sizeof(len));
        in.read(TeacherName[i], len); TeacherName[i][len] = '\0';
        int slen = 0; in.read((char*)&slen, sizeof(slen));
        in.read(TeacherSubject[i], slen); TeacherSubject[i][slen] = '\0';
    }
    in.close();
    cout << "Teachers read from Teachers.bin\n";
}


void StudentMenu() {
    int choice = 0;
    while (choice != 10) { // 10 = back to main
        cout << "\nStudent Menu\n";
        cout << "1. Add Student\n2. Display Student by ID\n3. Display All Students\n4. Search Student by Name\n5. Update Student\n6. Delete Student\n7. Sort by Name\n8. Sort by Marks\n9. Text IO (Save/Load)\n10. Back to Main Menu\nChoose: ";
        cin >> choice;
        switch (choice) {
            case 1: add(); break;
            case 2: dispID(); break;
            case 3: dispAll(); break;
            case 4: searchName(); break;
            case 5: update(); break;
            case 6: deleteStu(); break;
            case 7: sortName(); break;
            case 8: sortMarks(); break;
            case 9: textIO_students(); break;
            case 10: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice!\n"; break;
        }
    }
}

void TeacherMenu() {
    int choice = 0;
    while (choice != 10) {
        cout << "\n--- Teacher Menu ---\n";
        cout << "1. Add Teacher\n2. Display Teacher by ID\n3. Display All Teachers\n4. Search Teacher by ID (prints index)\n5. Search Teacher by Name (prints index)\n6. Update Teacher\n7. Delete Teacher\n8. Sort Teachers by Name\n9. List Teachers by Subject\n10. Back to Main Menu\nChoose: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1: addTeachers(); break;
            case 2: displayTeacherByID(); break;
            case 3: displayAllTeachers(); break;
            case 4: { int id; cout << "Enter ID: "; cin >> id; cout << "Index: " << searchTeacherByID(id) << endl; break; }
            case 5: { char name[100]; cout << "Enter Name: "; cin.ignore(); cin.getline(name,100); cout << "Index: " << searchTeacherByName(name) << endl; break; }
            case 6: updateTeacher(); break;
            case 7: deleteTeacher(); break;
            case 8: sortTeachersByName(); break;
            case 9: listTeachersBySubject(); break;
            case 10: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid!\n"; break;
        }
    }
}


int main() {

    cout << "Initializing Student & Teacher System...\n";
    allocateStudentMemory(5);
    allocateTeacherMemory(5);

    int choice;

    while (true) {
        cout << "\n MAIN MENU \n";
        cout << "1. Student Menu\n";
        cout << "2. Teacher Menu\n";
        cout << "3. Save Students (Binary)\n";
        cout << "4. Load Students (Binary)\n";
        cout << "5. Save Teachers (Binary)\n";
        cout << "6. Load Teachers (Binary)\n";
        cout << "7. Save Students (Text)\n";
        cout << "8. Load Students (Text)\n";
        cout << "9. Save Teachers (Text)\n";
        cout << "10. Load Teachers (Text)\n";
        cout << "0. Exit Program\n";
        cout << "\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                StudentMenu();
                break;

            case 2:
                TeacherMenu();
                break;

            case 3:
                writeStudentsInBinary();
                break;

            case 4:
                readStudentsFromBinary();
                break;

            case 5:
                writeTeachersInBinary();
                break;

            case 6:
                ReadTeachersFromBinary();
                break;

            case 7:
                // SAVE STUDENTS TEXT
                cout << "\nSaving students in text...\n";
                {
                    ofstream out("students.txt");
                    out << StudentCount << endl;
                    for (int i = 0; i < StudentCount; i++) {
                        out << StudentID[i] << endl;
                        out << StudentName[i] << endl;
                        out << StudentMarks[i] << endl;
                    }
                }
                cout << "Saved to students.txt\n";
                break;

            case 8:
                // LOAD STUDENTS TEXT
                cout << "\nLoading students from text...\n";
                {
                    ifstream in("students.txt");
                    if (!in) { cout << "students.txt not found!\n"; break; }

                    in >> StudentCount;
                    in.ignore();

                    if (StudentCount > StudentCapacity)
                        while (StudentCapacity < StudentCount)
                            resizeStudentArray();

                    for (int i = 0; i < StudentCount; i++) {
                        in >> StudentID[i];
                        in.ignore();
                        string n; getline(in, n);
                        copyStr(StudentName[i], n.c_str());
                        in >> StudentMarks[i];
                        in.ignore();
                    }
                }
                cout << "Loaded students.txt\n";
                break;

            case 9:
                // SAVE TEACHERS TEXT
                cout << "\nSaving teachers in text...\n";
                {
                    ofstream out("teachers.txt");
                    out << TeacherCount << endl;
                    for (int i = 0; i < TeacherCount; i++) {
                        out << TeacherID[i] << endl;
                        out << TeacherName[i] << endl;
                        out << TeacherSubject[i] << endl;
                    }
                }
                cout << "Saved to teachers.txt\n";
                break;

            case 10:
                // LOAD TEACHERS TEXT
                cout << "\nLoading teachers from text...\n";
                {
                    ifstream in("teachers.txt");
                    if (!in) { cout << "teachers.txt not found!\n"; break; }

                    in >> TeacherCount;
                    in.ignore();

                    if (TeacherCount > TeacherCapacity)
                        while (TeacherCapacity < TeacherCount)
                            resizeTeacherArray();

                    for (int i = 0; i < TeacherCount; i++) {
                        in >> TeacherID[i];
                        in.ignore();
                        string tn; getline(in, tn);
                        copyStr(TeacherName[i], tn.c_str());
                        string ts; getline(in, ts);
                        copyStr(TeacherSubject[i], ts.c_str());
                    }
                }
                cout << "Loaded teachers.txt\n";
                break;

            case 0:
                cout << "\nExiting program... Goodbye!\n";
                FreeAllArrays();
                return 0;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }
    }
}
