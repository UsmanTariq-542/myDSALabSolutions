#include <iostream>
#include<fstream>
#include<iomanip>
using namespace std;

int main()
{
    cout << "Enter task no u want to visit(1 to 3 only): ";
    int n;
    cin >> n;
    if (n <= 0) {
        cout << "Invalid task!";
        return 0;
    }

    n = n % 3;
    if (n == 0) n = 3;

    if (n==1) {
        ofstream fout("student.txt");  // creates a new file for writing

        if (!fout) {
            cout << "Sorry, some error occured in creating a file";
            return 0;
        }

        int rollno, marks;
        string fname, lname;

        cout << "Enter rollno: ";
        cin >> rollno;
        while (rollno != -999) {
            cout << "Enter First name: ";
            cin >> fname;
            cout << "Enter last name: ";
            cin >> lname;
            cout << "Enter marks: ";
            cin >> marks;
            while (marks < 0 || marks>100) {
                cout << "Invalid marks entered, enter again: ";
                cin >> marks;
            }
            cout << "--------------------------\n";

            // writing to file named "student.txt"
            fout << rollno << " " << fname << " " << lname << " " << marks << "\n";
            cout << "Enter rollno: ";
            cin >> rollno;
        }

        fout.close();
        cout << "Process is completed!\n";
        return 0;
    }
    
    else if (n == 2) {    // opening file created in task 1
        ifstream fin("student.txt");
        int rollno, marks;
        string fname, lname;
        cout << left<<setw(12)<<"RollNumber" << setw(23)<<"Name"<<setw(10)<<"Marks" << endl;
        cout << "------------------------------------------\n";
        while (fin >> rollno >> fname >> lname >> marks) {
            cout << left << setw(12) << rollno << setw(23) << (fname+" "+lname) << setw(10) << marks << endl;
        }

        fin.close();
        return 0;
    }

    else if (n == 3) {
        ifstream fin("input.txt");
        if (!fin) {
            cout << "Error in file opening\n";
        }
        else {
            int rollno;
            while (fin >> rollno) {
                cout << rollno << " ";
                int marks[10];
                int minmarks = 101, maxmarks = -1;
                for (int i = 0; i < 10; i++) {
                    fin >> marks[i];
                    cout << marks[i] << " ";   // sath sath output bhi on console
                    minmarks = min(marks[i], minmarks);
                    maxmarks = max(marks[i], maxmarks);
                }

                int difference = maxmarks - minmarks;
                cout << "-->" <<difference << endl;  // printing difference or range btw marks.
            }
            fin.close();
        }

        return 0;
    } 
}


