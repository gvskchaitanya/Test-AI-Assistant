#include <iostream>
#include <string>
#include <complex>

using namespace std;

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };
    Node* top;
    
public:
    Stack() : top(nullptr) {}

    Stack(const Stack& other) {
        top = nullptr;
        Node* current = other.top;
        while (current) {
            push(current->data);
            current = current->next;
        }
    }

    Stack& operator=(const Stack& other) {
        if (this == &other) return *this;
        while (!isEmpty()) pop();
        Node* current = other.top;
        while (current) {
            push(current->data);
            current = current->next;
        }
        return *this;
    }

    bool operator==(const Stack& other) {
        Node* current1 = top;
        Node* current2 = other.top;
        while (current1 && current2) {
            if (current1->data != current2->data) return false;
            current1 = current1->next;
            current2 = current2->next;
        }
        return current1 == current2;
    }

    void operator!() {
        Stack<T> temp;
        while (!isEmpty()) {
            temp.push(top->data);
            pop();
        }
        *this = temp;
    }

    void push(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (top) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    T peek() const {
        return top ? top->data : T();
    }

    void display() const {
        Node* current = top;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    friend ostream& operator<<(ostream& os, const Stack& stack) {
        Node* current = stack.top;
        while (current) {
            os << current->data << " ";
            current = current->next;
        }
        return os;
    }

    friend istream& operator>>(istream& is, Stack& stack) {
        T value;
        cout << "Enter value to push: ";
        is >> value;
        stack.push(value);
        return is;
    }

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }
};

int main() {
    int choice, intValue;
    string strValue;
    complex<double> compValue;

    cout << "Select the data type:\n";
    cout << "1. Integer\n2. String\n3. Complex\n";
    cin >> choice;

    if (choice == 1) {
        Stack<int> stack1, stack2;
        cout << "Enter 5 integer values:\n";
        for (int i = 0; i < 5; i++) {
            cin >> stack1;
        }
        cout << "Stack1: " << stack1 << endl;

        stack2 = stack1;
        cout << "Stack2 (copied from Stack1): " << stack2 << endl;

        cout << "Comparing Stack1 and Stack2: " << (stack1 == stack2 ? "Equal" : "Not Equal") << endl;

        cout << "Reversing Stack1!" << endl;
        !stack1;
        cout << "Reversed Stack1: " << stack1 << endl;

    } else if (choice == 2) {
        Stack<string> stack1, stack2;
        cout << "Enter 3 string values:\n";
        for (int i = 0; i < 3; i++) {
            cin >> stack1;
        }
        cout << "Stack1: " << stack1 << endl;

        stack2 = stack1;
        cout << "Stack2 (copied from Stack1): " << stack2 << endl;

        cout << "Comparing Stack1 and Stack2: " << (stack1 == stack2 ? "Equal" : "Not Equal") << endl;

        cout << "Reversing Stack1!" << endl;
        !stack1;
        cout << "Reversed Stack1: " << stack1 << endl;

    } else if (choice == 3) {
        Stack<complex<double>> stack1, stack2;
        cout << "Enter 3 complex values (real and imaginary parts):\n";
        for (int i = 0; i < 3; i++) {
            cin >> compValue;
            stack1.push(compValue);
        }
        cout << "Stack1: " << stack1 << endl;

        stack2 = stack1;
        cout << "Stack2 (copied from Stack1): " << stack2 << endl;

        cout << "Comparing Stack1 and Stack2: " << (stack1 == stack2 ? "Equal" : "Not Equal") << endl;

        cout << "Reversing Stack1!" << endl;
        !stack1;
        cout << "Reversed Stack1: " << stack1 << endl;

    } else {
        cout << "Invalid choice\n";
    }

return 0;
}