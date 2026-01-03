#include <iostream>
#include <string>

#include "Stack.h"

using namespace std;

template <typename T>
void printStack(const Stack<T>& s, const string& name) {
    cout << "Contents of " << name << ": ";
    Stack<T> temp = s;
    while (!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;
}

template <typename T>
void demonstrateIterators(Stack<T>& s) {
    try {
        cout << "\n--- Iterator demonstration ---\n";

        cout << "Forward iterator (top -> bottom): ";
        Iterator<T>* it1 = s.createForwardIterator();
        while (it1->hasNext()) {
            cout << it1->next() << " ";
        }
        delete it1;

        cout << "\nReverse iterator (bottom -> top): ";
        Iterator<T>* it2 = s.createReverseIterator();
        while (it2->hasNext()) {
            cout << it2->next() << " ";
        }
        delete it2;

        cout << "\n------------------------------\n";
    }
    catch (StackError& e) {
        e.ErrMsg();
    }
}

template <typename T>
void testStack(const string& typeName) {
    Stack<T> s("testStack_" + typeName);
    int choice;
    bool running = true;

    while (running) {
        cout << "\nMenu for Stack<" << typeName << ">:\n";
        cout << "1. Push element\n";
        cout << "2. Pop element\n";
        cout << "3. Get top element\n";
        cout << "4. Check if empty\n";
        cout << "5. Get size\n";
        cout << "6. Clear stack\n";
        cout << "7. Demonstrate copy constructor and assignment\n";
        cout << "8. Demonstrate move constructor and assignment\n";
        cout << "9. Demonstrate initializer list constructor\n";
        cout << "10. Trigger exceptions (pop/top on empty)\n";
        cout << "11. Print contents\n";
        cout << "12. Demonstrate iterators\n";
        cout << "13. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        try {
            switch (choice) {
                case 1: {
                    T val;
                    cout << "Enter value to push: ";
                    cin >> val;
                    s.push(val);
                    break;
                }
                case 2:
                    s.pop();
                    cout << "Popped successfully.\n";
                    break;

                case 3:
                    cout << "Top element: " << s.top() << endl;
                    break;

                case 4:
                    cout << "Stack is " << (s.empty() ? "empty" : "not empty") << endl;
                    break;

                case 5:
                    cout << "Stack size: " << s.size() << endl;
                    break;

                case 6:
                    s.clear();
                    cout << "Stack cleared.\n";
                    break;

                case 7: {
                    Stack<T> copy(s);
                    cout << "Copy constructed.\n";
                    Stack<T> assigned = s;
                    cout << "Copy assigned.\n";
                    break;
                }

                case 8: {
                    Stack<T> temp("temp");
                    temp.push(T());
                    Stack<T> moved(move(temp));
                    cout << "Move constructed.\n";
                    Stack<T> move_assigned = move(moved);
                    cout << "Move assigned.\n";
                    break;
                }

                case 9: {
                    Stack<T> init({T(), T()}, "initList");
                    cout << "Initializer list constructed.\n";
                    break;
                }

                case 10: {
                    Stack<T> emptyStack("empty");
                    emptyStack.pop();
                    emptyStack.top();
                    break;
                }

                case 11:
                    printStack(s, "stack");
                    break;

                case 12:
                    demonstrateIterators(s);
                    break;

                case 13:
                    running = false;
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (StackError& e) {
            e.ErrMsg();
        }
    }
}

int main() {
    int typeChoice;

    cout << "Choose type for Stack:\n";
    cout << "1. int\n";
    cout << "2. double\n";
    cout << "3. string\n";
    cout << "Enter choice: ";
    cin >> typeChoice;

    switch (typeChoice) {
        case 1: testStack<int>("int"); break;
        case 2: testStack<double>("double"); break;
        case 3: testStack<string>("string"); break;
        default: cout << "Invalid type choice.\n";
    }

    return 0;
}
