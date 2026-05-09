#include <iostream>
using namespace std;

/*   Row major order formula to map Ndimension array to 1D is 
*    Address[i][j][k] = baseAddress + (i*u2*u3 + j*u3 +k)*  wordsize ; 
*    where u1,u2,u3 are no of first,second and third dimension and wordsize is size of each element like 2bytes for int etc
*/

/*
     Column major order formula is 
     Address[i][j][k]= baseAddress + (k*u2*u1 + j*u1 + i)* wordsize;

     Note: we map because in memory arrays always stored in 1d for efficient storage.
*/

class Matrix {
private:
    int* data;
    int rows, cols;

public:
    Matrix(int m, int n,int val=0) {     // constructor
        if (m > 0 && n > 0) {
            rows = m, cols = n;
            data = new int[rows * cols];

            if (val == -1) {   // suppose -1 val means we have to randomly initialize
                for (int i = 0; i < rows * cols; i++) {
                    data[i] = rand()%18 +1;    // 1-18 values range.
                }
            }
            else {
                for (int i = 0; i < rows * cols; i++) {
                    data[i] = val;
                }
            }
        }
    }

    ~Matrix() {
        delete[] data;      // destructor to free up space bcz pointer allocates memory on heap so we take care of its deletion.
        data = nullptr;
    }

    int get(int i, int j) const{
        if (i<0 || i >= rows || j<0 || j >= cols) {
            cout << "Out of bound indexes,returning -99999 as sentinal value!\n";
            return -99999;
        }

        int index = i * cols + j;
        return data[index];
    }

    void set(int i, int j, int v) {
        if (i < 0 || i >= rows || j < 0 || j >= cols) {
            cout << "Out of bound indexes, cant set our values!\n";
            return;
        }

        int index = i * cols + j;
        data[index] = v;
        cout << "Your data is set to new value "<<v<<" at index[" << i << "][" << j << "]\n";
    }

    void print(void) {
        cout << "Printing matrix data: \n";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int index = i * cols + j;
                cout << data[index]<<" ";
            }

            cout << "\n";
        }
    }

    void transpose(void) {   
        // in place will work if we have a square matrix then we do data[j*rows+i]= data[i*cols+j]; to get transpose but if its
        // not a square matrix then we need to allocate new memory of newer dimensions.

        int* newData = new int[rows * cols];
        
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                newData[j * rows + i] = data[i * cols + j];
            }
        }

        delete[] data;
        data = nullptr;

        data = newData;
        int temp = rows;    // updating rows and cols for newer dimensions
        rows = cols;
        cols = temp;
    }

    void printSubMatrix(int r1, int r2, int c1, int c2) {
        if (r1 < 0 || r2<0 || c1<0 || c2<0 || r1 >= rows || r2 >= rows || r1>r2 || c1 >= cols || c2>cols || c1>c2) {
            cout << "Invalid operation attempt, printing nothing!";
            return;
        }
        cout << "Printing submatrix: \n";
        for (int i = r1; i <= r2; i++) {
            for (int j = c1; j <= c2; j++) {
                cout << data[i * cols + j]<<" ";
            }

            cout << endl;
        }
    }
    // 14 by 8 
    void makeEmpty(int n) {
        if (n >= rows) {
            n = rows;
        }

        if (n >= cols) {
            n = cols;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                data[i*cols+j] = 0;
            }
        }
    }

    void add(const Matrix& first, const Matrix& second) {    // passed by reference
        if (first.rows != second.rows || first.cols != second.cols) {
            cout << "Invalid dimensions so cant perform addition!\n";
            return;
        }
        
        int* newData = new int[first.rows * first.cols];

        for (int i = 0; i < first.rows; i++) {
            for (int j = 0; j < first.cols; j++) {
                newData[i * first.cols + j] = first.data[i * first.cols + j] + second.data[i * first.cols + j];
            }
        }

        delete[] data;
        data = newData;
        rows = first.rows;
        cols = first.cols;
    }
};


int main()
{
    srand(time(0));
    Matrix m1(3, 4),m2(2,6,-1);
    m1.print();
    m1.set(0, 2, 8);
    m1.set(2, 3, 9);
    cout<<"Data at m1[0][2] is: "<<m1.get(0, 2)<<endl;
    m1.print();

    cout << "After filling matrix 2 with random data,printing it: \n";
    m2.print();
    m2.transpose();
    cout << "After taking transpose: \n";
    m2.print();

    m2.printSubMatrix(3, 5, 0, 1);

    m2.makeEmpty(3);
    cout << "After making some part empty: \n";
    m2.print();

    Matrix first(3, 4, -1), second(3, 4, -1);
    Matrix sum(3,1);
    sum.add(first, second);
    sum.print();
}
