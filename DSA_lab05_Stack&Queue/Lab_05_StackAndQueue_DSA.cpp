#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class Stack
{
private:
    // Data members
    T* data; // Array of items (dynamically allocated based no MAX_SIZE)
    int top; // Index of the top item in the stack
    const int MAX_SIZE; // Maximum capacity of the stack

public:
    // Constructor
    Stack(const int max_SIZE = 10): MAX_SIZE(max_SIZE){ // Default MAX_SIZE set to 10
        top = -1;
        data = new T[MAX_SIZE];     // instead of hardcoding , we use T as generic type and later use int,char etc.
    }

    // Destructor
    ~Stack() {
        delete[] data;
        data = nullptr;
    }

    // Push a new item onto the stack
    void push(const T newItem) { 
        if (isFull()) {
            cout << "Stack is Full, so no insertion allowed\n";
            return;
        }
        else {
            top++;
            data[top] = newItem;
        }
    }

    // Pop an item from the stack
    void pop() { 
        if (isEmpty()) {
            cout << "Stack is empty, so cant pop elements\n";
            return;
        }

        top--;
    }

    // Clear the stack
    void clear() {
        top = -1;
    }

    // Return item at the top of the stack
    T getTop() const {
        return data[top];
    }

    // Check if the stack is empty
    bool isEmpty() const {
        return top == -1;
    }

    // Check if the stack is full
    bool isFull() const {
        if (top == MAX_SIZE - 1) return true;
        return false;
    }

    // Outputs the data in the stack.
    // If the stack is empty, output "Empty Stack".
    // If not, display elements from top to bottom.
    void showStructure() const {
        if (isEmpty()) {
            cout << "Empty Stack\n";
            return;
        }

        int temp = top;
        cout << "Stack elements from top to bottom: \n";
        while (temp != -1) {
            cout << data[temp] << "  ";
            temp--;
        }
    }
};

// -----------------------------------------------------------------------------------------------------------------

template <class T>
class Queue
{
private:
    // Data members
    T* data; // Array of items (dynamically allocated based no MAX_SIZE)
    int front; // Index of the front item in the queue
    int rear; // Index of the rear item in the queue
    const int MAX_SIZE; // Maximum capacity of the queue

public:
    // Constructor
    Queue(const int maxSize = 5): MAX_SIZE(maxSize) {     // Default MAX_SIZE set to 10
        front = -1;
        rear = -1;
        data = new T[MAX_SIZE];
    }

    // Destructor
    ~Queue() {
        delete[] data;
        data = nullptr;
    }

    void enQueue(const T newItem) { 
        if (isFull()) {
            cout << "Queue is Full, so cant enque new element\n";
            return;
        }
        
        if (isEmpty()) {
            front = 0;
            rear = 0;
            data[rear] = newItem;
        }
        else {
            rear = (rear + 1) % MAX_SIZE;
            data[rear] = newItem;
        }
    }

    void deQueue() { 
        if (isEmpty()) {
            cout << "Queue is empty, dequeue operation not possible\n";
            return;
        }
        
        if (front == rear) {
            front = rear = -1;
        }
        else {
            front=(front+1)% MAX_SIZE;
        }
    }


    void clear() { 
        front = rear = -1;
    }

    T getFront() const {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return T();
        }
        else {
            return data[front];
        }
    }

    
    T getRear() const { 

        if (isEmpty()) {
            cout << "Queue is empty\n";
            return T();
        }
        else {
            return data[rear];
        }
    }

    bool isEmpty() const { 
        if (front == -1 && rear == -1) {
            return true;
        }
        return false;
    }

    bool isFull() const { // Check if the queue is full
        if ((rear + 1) % MAX_SIZE == front) {
            return true;
        }
        return false;
    }

    // If not empty, display elements from front to rear.
    void showStructure() const {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }
        cout << "  ----- Displaying queue data:----- \n";
        if (front == rear) {    // just one element
            cout << data[front] << "  ";
            return;
        }

        int tempfront = front;
        while (tempfront != rear) {
            cout << data[tempfront] << "  ";
            tempfront=(tempfront+1)% MAX_SIZE;
        }
        cout << data[tempfront];
    }
};


int main()
{
    cout << "Do u want to test stack or queue working?? , if stack->1 ,else if queue->2: ";
    int n;
    cin >> n;
    if (n == 1) {
        Stack<int> s;

        cout << "=== Initial Stack State ===\n";
        cout << "Is Empty? " << (s.isEmpty() ? "Yes" : "No") << endl;
        cout << "Is Full? " << (s.isFull() ? "Yes" : "No") << endl;
        s.showStructure();

        cout << "\n=== Pushing Elements ===\n";
        for (int i = 1; i <= 5; i++) {
            cout << "Pushing " << i * 10 << endl;
            s.push(i * 10);
            s.showStructure();
        }

        cout << "\n=== Checking Top Element ===\n";
        cout << "Top Element: " << s.getTop() << endl;

        cout << "\n=== Popping Elements ===\n";
        while (!s.isEmpty()) {
            s.pop();
            cout << "Popped one element from top: " << endl;
            s.showStructure();
        }

        cout << "\n=== Stack After Popping All Elements ===\n";
        cout << "Is Empty? " << (s.isEmpty() ? "Yes" : "No") << endl;
        s.showStructure();

        cout << "\n=== Testing Underflow (Pop on Empty Stack) ===\n";
        s.pop();   // should handle underflow safely

        cout << "\n=== Testing Clear Function ===\n";
        s.push(100);
        s.push(200);
        s.showStructure();
        s.clear();
        cout << "After clear():\n";
        s.showStructure();

        cout << "\n=== Testing Overflow ===\n";
        while (!s.isFull()) {
            s.push(1);
        }
        s.showStructure();
        cout << "Is Full? " << (s.isFull() ? "Yes" : "No") << endl;
        s.push(999);  // should handle overflow safely

        cout << "\n=== Final Stack State ===\n";
        s.showStructure();
    }

    else if (n == 2) {
        cout << "===== Testing Queue<int> =====\n";
        Queue<int> qi;

        cout << "Is Empty? " << (qi.isEmpty() ? "Yes" : "No") << endl;
        cout << "Is Full? " << (qi.isFull() ? "Yes" : "No") << endl;
        qi.showStructure();

        cout << "\n-- Enqueue elements --\n";
        for (int i = 1; i <= 5; i++) {
            qi.enQueue(i * 10);
            qi.showStructure();
        }

        cout << "\nFront Element: " << qi.getFront() << endl;
        cout << "Rear Element: " << qi.getRear() << endl;

        cout << "\n-- Dequeue elements --\n";
        while (!qi.isEmpty()) {
            cout << "  Dequeued\n";
            qi.deQueue();
            qi.showStructure();
        }

        cout << "\n-- Underflow Test --\n";
        qi.deQueue();   

        cout << "\n-- Clear Test --\n";
        qi.enQueue(100);
        qi.enQueue(200);
        qi.showStructure();
        cout << "\n";
        qi.clear();
        qi.showStructure();

    }

    else {
        cout << "invalid choice\n";
    }
    return 0;
}


