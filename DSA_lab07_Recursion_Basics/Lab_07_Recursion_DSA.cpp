#include <iostream>
#include <algorithm>
using namespace std;

double power(double x, int n) {
    if (n == 1) {
        return x;    // base case 
    }

    double result = x * power(x, n - 1);   // recursive case
}

int arraySum(int A[], int n) {
    if (n == 1) {
        return A[0];
    }

    return arraySum(A, n - 1) + A[n-1];
}

void reverseSubArray(int A[], int start, int end) {
    if (start >= end) {
        return;
    }

    swap(A[start], A[end]);
    reverseSubArray(A, start + 1, end - 1);    // changes reflect bcz A[] is given starting address of Array A.
}

bool recursiveLinearSearch(int A[], int start, int end, int target) {
    if (start == end) {
        if (A[start] == target) return true;
        return false;
    }

    if (A[start] == target) return true;
    recursiveLinearSearch(A, start + 1, end, target);
}

bool checkSum(int A[], int start, int end, int k) {
    if (start == end) {
        return false;
    }

    int remain = k-A[start];
    if (recursiveLinearSearch(A, start + 1, end, remain)) {   // means found
        return true;
    }

    else checkSum(A, start + 1, end, k);
}

int main()
{
    cout << "Enter task no(1 to 4 only): ";
    int task;
    cin >> task;
    if (task == 1) {
        int x, n;
        cout << "Enter the number and power of that number to find answer: \n";
        cout << "Enter Number: ";
        cin >> x;
        cout << "Enter its power: ";
        cin >> n;
        cout << x << " raised to power " << n << " is: " << power(x, n);
    }
    else if (task == 2) {
        const int s = 6;
        int arr[s];
        cout << "Enter elements of an array(size:6): ";
        for (int i = 0; i < s; i++) {
            cin >> arr[i];
        }

        cout << "Sum of array is : " << arraySum(arr, s) << endl;
    }
    else if (task == 3) {
        const int s = 6;
        int arr[s];
        cout << "Enter elements of an array(size:6): ";
        for (int i = 0; i < s; i++) {
            cin >> arr[i];
        }

        cout << "Enter start and end index from an array from where u want to reverse this array: ";
        int start, end;
        cout << "Enter Starting index: ";
        cin >> start;
        cout << "Enter ending index: ";
        cin >> end;
        if (start >= end || start<0 || end>s - 1) {
            cout << "Invalid operation\n";
        }
        else {
            reverseSubArray(arr, start, end);
        }

        cout << "Array after reversing will be: ";
        for (int i = 0; i < s; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    else if (task == 4) {
        const int s = 5;
        int arr[s];
        cout << "Enter elements of an array: ";
        for (int i = 0; i < s; i++) {
            cin >> arr[i];
        }

        char ch;
        do {
            int k;
            cout << "Enter value for k: ";
            cin >> k;
            if (checkSum(arr, 0, s - 1, k)) {
                cout << k << " can be obtained by adding two elements of the array\n";
            }
            else {
                cout << k << " can not be obtained by adding two elements of the array\n";
            }
            cout << "More(y/n)? ";
            cin >> ch;
        } while (ch=='y' && ch != 'n');
    }

}
