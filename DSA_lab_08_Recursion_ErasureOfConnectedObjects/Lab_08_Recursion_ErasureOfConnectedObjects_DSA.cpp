#include <iostream>
#include<vector>
using namespace std;

void eraseObject(vector<vector<int>>& vec, int r, int c, int i, int j) {
    if (vec[i][j] == 0) return;

    vec[i][j] = 0;    // if 1 then 0 kro and uska left, right,up,down ko b check krna and 1 s 0 kr dena.
    if (i != 0) {
        eraseObject(vec, r, c, i - 1, j);    // checking top side 
    }

    if (i < r - 1) {
        eraseObject(vec, r, c, i + 1, j);  // checking bottom side
    }

    if (j != 0) {
        eraseObject(vec, r, c, i, j - 1);   // checking left side
    }

    if (j < c - 1) {
        eraseObject(vec, r, c, i, j + 1);  // checking right side
    }
}

void display(vector<vector<int>>& vec, int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cout << vec[i][j] << "  ";
        }
        cout << endl;
    }
}

int main()
{
    vector<vector<int>> v1;
    int rows = 5, cols = 5;
    v1 = { { 1,1,0,1,0 } ,{1,0,1,1,0},{1,0,1,1,0},{0,1,1,0,0},{0,0,0,1,1}};
    display(v1, 5, 5);

    eraseObject(v1, 5, 5, 2, 3);
    cout << endl;
    cout << "After erasing black objects: \n";
    display(v1, 5, 5);

    // ------------------------------------------------
    cout << "------------------------------------\n";
    cout << "Testing another vector: \n";
    vector<vector<int>> v2;
    v2 = { {1,0,1,1,0},{1,0,0,1,0} ,{0,0,0,1,0},{1,1,0,0,0},{1,1,0,1,1} };
    display(v2, 5, 5);

    eraseObject(v2, 5, 5, 1, 3);
    cout << endl;
    cout << "After erasing black objects: \n";
    display(v2, 5, 5);

}
