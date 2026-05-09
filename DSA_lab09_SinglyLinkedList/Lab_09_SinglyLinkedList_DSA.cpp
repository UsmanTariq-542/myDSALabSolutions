#include <iostream>
#include<fstream>
#include<string>
using namespace std;


class Student
{
    friend class StudentList;
private:
    int id; // ID of the student
    string name; // Name of the student
    float cgpa; // CGPA of the student
    Student* next; // Pointer to the next node in the list
public:
    Student(int id, string name, float cgpa, Student* next = nullptr) {
        this->id = id;
        this->name = name;
        this->cgpa = cgpa;
        this->next = next;
    }

    void studentDetails() const {
        cout << "Student ID is: " << id << endl;
        cout << "Student Name is: " << name << endl;
        cout << "Student CGPA is: " << cgpa << endl;
    }
};

// ------------------------------------------------------------------------------------

class StudentList {
private:
    Student* head; // Start of the list
    Student* cursor; // Current item in the list
public:
    StudentList() {
        head = NULL;
        cursor = NULL;
    }
    
    ~StudentList() {
        delete head;
        head = nullptr;
    }
    
    // Member functions
    void insert(const Student& newStd) {
        Student* node = new Student(newStd);
        if (head == nullptr) {
            head = node;
            cursor = node;
        }
        else {
            Student* temp = cursor->next;
            cursor->next = node;
            cursor = cursor->next;
            cursor->next = temp;
        }
    }

    void remove(int id) {
        Student* prev = NULL,*curr=head;
        while(curr!=NULL && curr->id!=id){
            prev = curr;
            curr = curr->next;
        }

        if (curr == NULL) {
            return;
        }
        else if(prev==nullptr){     // deleting head node
            head = curr->next;    // head=head->next is also same
        }
        else {
            prev->next = curr->next;   // 2nd to last node case
        }

        delete curr;
        curr = nullptr;
    }

    // Searches for students by CGPA
    void search(float cgpa) const {
        Student* curr = head;
        while (curr != NULL) {
            if (curr->cgpa == cgpa) {
                curr->studentDetails();
                cout << "----------------------\n";
            }

            curr = curr->next;
        }
    }

    // Replaces or appends a student
    void replace(const Student& newStd) {
        Student* curr = head;
        while (curr->next) {
            if (curr->next->id == newStd.id) {   // id always unique
                Student* temp = curr->next;
                curr->next = new Student(newStd);
                curr = curr->next;
                curr->next = temp->next;
                delete temp;
                temp = nullptr;
            }
            else {
                curr = curr->next;
            }
        }

        if (curr->next == NULL) {
            curr->next = new Student(newStd);
            curr = curr->next;                      // no matching id found so appending at last.
            curr->next = NULL;
        }
    }

    // Checks if the list is empty
    bool isEmpty() const {
        if (head == nullptr) return true;
        return false;
    }

    // Moves cursor to the beginning
    void gotoBeginning() {
        cursor = head;     // bcz head always stays same at start.
    }

    // Moves cursor to the end
    void gotoEnd() {
        while (cursor->next) {
            cursor = cursor->next; // moves cursor to last node.
        }
    }

    // Moves cursor to the next item
    bool gotoNext() {
        if (cursor->next) {
            cursor=cursor->next;
            return true;
        }
        return false;
    }

    // Moves cursor to the previous item
    bool gotoPrior() {
        if (head == nullptr || head->next == nullptr) {    // 0 or 1 nodes in list
            return false;
        }
        else {
            Student* curr = head;
            while (curr->next) {
                if (curr->next == cursor) {
                    cursor = curr;
                    return true;
                }
                curr = curr->next;
            }
        }
    }

    // Returns the student at cursor
    Student getCursor() const {
        if (cursor != NULL) {
            return *cursor;
        }
    }

    // Displays the list structure
    void showStructure() const {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Student* curr = head;
        while (curr) {
            curr->studentDetails();
            curr = curr->next;
        }
    }

    // additional member function for reading data from file named input.txt
    void readFromFile(const string& filename) {
        ifstream fin(filename);

        if (!fin) {
            cout << "Error: Unable to open input file." << endl;
            return;
        }

        string line;
        while (getline(fin, line)) {

            if (line.empty()) continue;   // skip blank line

            int id = stoi(line);

            string name;
            getline(fin, name);

            string cgpaLine;
            getline(fin, cgpaLine);
            float cgpa = stof(cgpaLine);

            Student s(id, name, cgpa);
            insert(s);   
        }

        fin.close();
    }
};


int main()
{
    StudentList list;
    list.readFromFile("input.txt");
    list.showStructure();

    cout << "\n===== Test 3: isEmpty after insert =====\n";
    cout << (list.isEmpty() ? "List is empty\n" : "List is NOT empty\n");

    cout << "\n===== Test 4: Cursor navigation =====\n";
    list.gotoBeginning();
    cout << "Cursor at beginning:\n";
    list.getCursor().studentDetails();

    list.gotoNext();
    cout << "\nCursor after gotoNext:\n";
    list.getCursor().studentDetails();

    list.gotoEnd();
    cout << "\nCursor at end:\n";
    list.getCursor().studentDetails();

    list.gotoPrior();
    cout << "\nCursor after gotoPrior:\n";
    list.getCursor().studentDetails();

    cout << "\n===== Test 5: Search by CGPA (3.28) =====\n";
    list.search(3.28);

    cout << "\n===== Test 6: Remove student (ID = 102) =====\n";
    list.remove(102);
    cout << "After removal:\n";
    list.showStructure();

    cout << "\n===== Test 7: Remove head (ID = 101) =====\n";
    list.remove(101);
    cout << "After removing head:\n";
    list.showStructure();

    cout << "\n===== Test 8: Replace existing student (ID = 103) =====\n";
    Student s4(103, "Sara Khan", 3.9);
    list.replace(s4);
    cout << "After replacement:\n";
    list.showStructure();

    cout << "\n===== Test 9: Replace non-existing student (append case) =====\n";
    Student s5(4, "Usman", 3.4);
    list.replace(s5);
    cout << "After appending:\n";
    list.showStructure();

    cout << "\n===== Test 10: Read from file =====\n";
    StudentList fileList;
    fileList.readFromFile("input.txt");
    fileList.showStructure();

    cout << "\n===== All tests completed successfully =====\n";
    return 0;
}
