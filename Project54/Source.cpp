#include <iostream>
#include <stdexcept> 
using namespace std;

template<typename T>
class Queue {
private:
    int count; 
    T* p;       

public:
    Queue() : count(0), p(nullptr) {}

    Queue(const Queue& other) {
        count = other.count;
        if (count > 0) {
            p = new T[count];
            for (int i = 0; i < count; i++) {
                p[i] = other.p[i];
            }
        }
        else {
            p = nullptr;
        }
    }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            delete[] p;
            count = other.count;
            if (count > 0) {
                p = new T[count];
                for (int i = 0; i < count; i++) {
                    p[i] = other.p[i];
                }
            }
            else {
                p = nullptr;
            }
        }
        return *this;
    }

    ~Queue() {
        delete[] p;
    }

    void push(const T& element) {
        T* newArray = new T[count + 1];
        for (int i = 0; i < count; i++) {
            newArray[i] = p[i];
        }
        newArray[count] = element;
        delete[] p;
        p = newArray;
        count++;
    }

    void pop() {
        if (IsEmpty()) {
            throw runtime_error("Queue is empty. Cannot pop.");
        }
        T* newArray = nullptr;
        if (count > 1) {
            newArray = new T[count - 1];
            for (int i = 1; i < count; i++) {
                newArray[i - 1] = p[i];
            }
        }
        delete[] p;
        p = newArray;
        count--;
    }

    T& GetItem() {
        if (IsEmpty()) {
            throw runtime_error("Queue is empty. No items to get.");
        }
        return p[0];
    }

    void clear() {
        delete[] p;
        p = nullptr;
        count = 0;
    }

    bool IsEmpty() const {
        return count == 0;
    }

    int GetN() const {
        return count;
    }
    void print() const {
        cout << "Queue: ";
        for (int i = 0; i < count; i++) {
            cout << p[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    Queue<int> q;

    q.push(10);
    q.push(20);
    q.push(30);

    q.print();

    cout << "First element: " << q.GetItem() << endl;

    q.pop();
    q.print();

    cout << "Is empty? " << (q.IsEmpty() ? "Yes" : "No") << endl;

    q.clear();
    cout << "After clear:" << endl;
    q.print();

    return 0;
}
