#include <iostream>
#include<vector>
using namespace std;


int intersection1(vector<int>& A, vector<int>& B, vector<int>& C, int n) {   // for task 01
    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (A[i] == B[j]) {
                C.push_back(A[i]);
                index++;
                break;   // like inner loop breaks here and i goes to next iteration.
            }
        }
    }
    
    return index;
}

bool binarySearch(vector<int>& arr, int target) {     // logN time complexity
    int left = 0,right=arr.size()-1;
    while (left<=right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return true;
        }
        else if (arr[mid] > target) {
            right = mid-1;
        }
        else if (arr[mid] < target) {
            left = mid+1;
        }
    }

    return false;
}

int intersection2(vector<int>& A, vector<int>& B, vector<int>& C, int n) {   // sorted input arrays A and B
    for (int i = 0; i < n; i++) {   
        if (binarySearch(B, A[i])) {
            C.push_back(A[i]);
        }
    }

    int size = C.size();
    return size;
}

int findKthSmallest(int A[], int n, int k) {
    for (int j = 0; j < k; j++) {
        int smallest = INT_MAX;
        int index = -1;
        for (int i = 0; i < n; i++) {
            if (A[i] < smallest) {
                smallest = A[i];
                index = i;
            }
        }

        if (j == k - 1) {    // last k iteration
            return smallest;
        }

        A[index] = 9999;    // sab s smallest val ko hm n aik bari value assign krdi so its no more smallest. 
    }
    
}


int main()
{
    int n;
    cout << "Enter task u want to go: ";
    cin >> n;
    if (n <= 0) return 0;
    if (n > 3) n = n % 3; 
    if (n == 0) n = 3;

    if (n == 1) {
        cout << "Task 01\n";
        vector<int> A = { 7,1,5,3 };
        vector<int> B = { 4,3,8,5 };
        vector<int> C;
        cout << "Elements of A are: ";
        for (int i = 0; i < 4; i++) {
            cout << A[i] << " ";
        }
        cout << endl;

        cout << "Elements of B are: ";
        for (int i = 0; i < 4; i++) {
            cout << B[i] << " ";
        }
        cout << endl;


        int Csize=intersection1(A, B, C, 4);
        cout << "Intersecting elements of A and B arrays are: [";
        for (int i = 0; i < Csize; i++) {
            if (i == Csize - 1) cout << C[i];
            else {
                cout << C[i] << ",";
            }
        }
        cout << "]"<<endl;
    }

    else if (n == 2) {
        cout << "Task 02\n";
        vector<int> A = {1,3,5,9 };
        vector<int> B = { 3,5,8,9 };
        vector<int> C;
        cout << "Elements of A are: ";
        for (int i = 0; i < 4; i++) {
            cout << A[i] << " ";
        }
        cout << endl;

        cout << "Elements of B are: ";
        for (int i = 0; i < 4; i++) {
            cout << B[i] << " ";
        }
        cout << endl;

        int csize = intersection2(A, B, C, 4);
        cout << "Intersecting elements of A and B arrays are: [";
        for (int i = 0; i < csize; i++) {
            if (i == csize - 1) cout << C[i];
            else {
                cout << C[i] << ",";
            }
        }
        cout << "]" << endl;
    }

    else if (n == 3) {
        cout << "Task 03\n";
        int A[] = { 9, 3, 2, 8, 5, 6, 7 };
        int size = 7;
        int k = 1;
        int result=findKthSmallest(A, size, k);
        cout << "Kth smallest number is : " << result << endl;
    }


    return 0;
}
