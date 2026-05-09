#include <iostream>
using namespace std;

struct Point3D
{
    float x, y, z;
    Point3D(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
    Point3D() {
        // default constructor
    }
};

class PointList {
private:
    Point3D* data;
    int maxSize;
    int curSize;
    int cursor;
public:
    // constructor
    PointList(int maxSize) {
        data = new Point3D[maxSize];
        this->maxSize = maxSize;
        curSize = 0;
        cursor = -1;
    }

    // Destructor
    ~PointList() {
        delete[] data;
        data = NULL;
    }

    bool isEmpty() {
        if (curSize == 0) {
            return true;
        }
        return false;
    }

    bool isFull() {
        if (curSize == maxSize) return true;
        return false;
    }

    void insert(Point3D newPoint) {
        if (!isFull()) {
            data[curSize] = newPoint;
            cursor = curSize;   // cursor is just logical movement and not must to be at last index.
            curSize++;
        }
        else if (isFull()) {
            cout << "List is full so cant insert new point\n";
        }
    }

    void showStructure() {
        if (isEmpty()) {
            cout << "List is empty, right now!\n";
        }
        else {
            for (int i = 0; i < curSize; i++) {
                cout << "Point " << i + 1 << " coordinates are: ";
                cout << "(" << data[i].x << "," << data[i].y << "," << data[i].z <<")" << endl;
            }
        }
    }

    Point3D getCursor() {
        if (isEmpty()) {
            cout << "List is empty, so returning empty Point3D object\n";
            return Point3D(-1, -1, -1);
        }
        
        Point3D temp = data[cursor];
        return temp;
    }

    void gotoBeginning() {
        if (!isEmpty()) {
            cursor = 0;
        }
    }

    void gotoEnd() {
        if (!isEmpty()) {
            cursor = curSize - 1;
        }
    }

    bool gotoNext() {
        if (!isEmpty() && cursor < curSize - 1) {
            cursor++;
            return true;
        }
        else return false;
    }

    bool gotoPrior() {
        if (!isEmpty() && cursor > 0) {
            cursor--;
            return true;
        }
        return false;
    }

    void clear() {
        cursor = -1;
        curSize = 0;
    }

    bool replace(Point3D newPoint) {
        if(cursor>=0 && cursor <=curSize-1)
        {
            data[cursor] = newPoint;
            return true;
        }
        return false;
    }

    void remove() {
        if (!isEmpty()) {
            data[cursor] = data[curSize - 1];

            curSize--;

            // Adjust cursor
            if (curSize == 0)
            {
                cursor = -1;   // list became empty
            }
            else if (cursor == curSize)
            {
                cursor = 0;    // move cursor to beginning
            }
        }
    }
};


int main()
{
    PointList pl(4);

    cout << "Initially:\n";
    cout << "Is list empty? " << pl.isEmpty() << endl;
    cout << "----------------------------\n";

    // Insert points
    pl.insert(Point3D(1, 2, 3));
    pl.insert(Point3D(4, 5, 6));
    pl.insert(Point3D(7, 8, 9));

    cout << "After inserting 3 points:\n";
    pl.showStructure();
    cout << "----------------------------\n";

    // Test getCursor
    Point3D cur = pl.getCursor();
    cout << "Cursor is at: (" << cur.x << "," << cur.y << "," << cur.z << ")\n";
    cout << "----------------------------\n";

    // Move cursor to beginning
    pl.gotoBeginning();
    cur = pl.getCursor();
    cout << "After gotoBeginning, cursor at: ";
    cout << "(" << cur.x << "," << cur.y << "," << cur.z << ")\n";
    cout << "----------------------------\n";

    // Move cursor next
    pl.gotoNext();
    cur = pl.getCursor();
    cout << "After gotoNext, cursor at: ";
    cout << "(" << cur.x << "," << cur.y << "," << cur.z << ")\n";
    cout << "----------------------------\n";

    // Move cursor to end
    pl.gotoEnd();
    cur = pl.getCursor();
    cout << "After gotoEnd, cursor at: ";
    cout << "(" << cur.x << "," << cur.y << "," << cur.z << ")\n";
    cout << "----------------------------\n";

    // Replace current point
    pl.replace(Point3D(100, 200, 300));
    cout << "After replace at cursor:\n";
    pl.showStructure();
    cout << "----------------------------\n";

    // Remove current point
    pl.remove();
    cout << "After remove():\n";
    pl.showStructure();
    cout << "----------------------------\n";

    // Insert until full
    pl.insert(Point3D(10, 11, 12));
    pl.insert(Point3D(13, 14, 15));

    cout << "After inserting more points:\n";
    pl.showStructure();
    cout << "----------------------------\n";

    // Try inserting when full
    pl.insert(Point3D(99, 99, 99));
    cout << "----------------------------\n";

    // Clear list
    pl.clear();
    cout << "After clear():\n";
    pl.showStructure();
    cout << "Is list empty? " << pl.isEmpty() << endl;

    return 0;
}
