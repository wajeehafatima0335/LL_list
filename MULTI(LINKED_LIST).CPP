#include <iostream>
#include <string>

using namespace std;

struct SNode {
    string Sno;   //student number(b34-123) 
    SNode* SNext;  //next pointer(student)
};

struct CNode {
    string Cno;     //course number 
    CNode* CNext;   //next pointer(course)
    SNode* Stu_list; //pointer =student_list
};

CNode* Clist = NULL;

//Course Insertion
void insert_course(string Cno) {
    CNode* temp = new CNode; // Use 'new' in C++
    temp->Cno = Cno;
    temp->CNext = NULL;
    temp->Stu_list = NULL;

    if (Clist == NULL) {
        Clist = temp;
        return;
    }
    CNode* Ccurr = Clist;
    while (Ccurr->CNext != NULL) {
        Ccurr = Ccurr->CNext;
    }
    Ccurr->CNext = temp;
}

//Student Insertion
void insert_student(string Sno, string Cno) {
    CNode* Ccurr = Clist;
    while (Ccurr != NULL) {
        if (Ccurr->Cno == Cno) {
            SNode* temp = new SNode;
            temp->Sno = Sno;
            temp->SNext = NULL;

            if (Ccurr->Stu_list == NULL) {
                Ccurr->Stu_list = temp;
            } else {
                SNode* Scurr = Ccurr->Stu_list;
                while (Scurr->SNext != NULL) { // Find the end of student list
                    Scurr = Scurr->SNext;
                }
                Scurr->SNext = temp;
            }
            cout << "Student added to " << Cno << endl;
            return;
        }
        Ccurr = Ccurr->CNext;
    }
    cout << "Course " << Cno << " not found!" << endl;
}

// Display Function
void display() {
    if (Clist == NULL) {
        cout << "The list is empty" << endl;
        return;
    }
    CNode* Ccurr = Clist;
    while (Ccurr != NULL) {
        cout << "Course: " << Ccurr->Cno << " -> Students: ";
        SNode* Scurr = Ccurr->Stu_list;
        if (Scurr == NULL) cout << "No students enrolled.";
        while (Scurr != NULL) {
            cout << "(" << Scurr->Sno << ") ";
            Scurr = Scurr->SNext;
        }
        cout << endl;
        Ccurr = Ccurr->CNext;
    }
}

int main() {
    int choice; // Changed to int for switch-case
    string c, s;

    while (true) {
        cout << "\n1: Insert Course | 2: Insert Student | 3: Display | 4: Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 4) break;

        switch (choice) {
            case 1:
                cout << "Enter Course No: ";
                cin >> c;
                insert_course(c);
                break;
            case 2:
                cout << "Enter Seat No: ";
                cin >> s;
                cout << "Enter Course No: ";
                cin >> c;
                insert_student(s, c);
                break;
            case 3:
                display();
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}
