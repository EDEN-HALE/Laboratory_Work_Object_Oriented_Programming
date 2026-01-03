#include <iostream>
#include <string>
#include <initializer_list>
#include <stdexcept>

using namespace std;

namespace containers {

    template <typename T>
    class PQueue {
    public:
        struct Node {
        public:
            T value;
        private:
            Node* next;
            Node* prev;
            
            Node(const T& val, Node* nxt = nullptr, Node* prv = nullptr)
                : value(val), next(nxt), prev(prv) {}
                
            friend class PQueue;
        };

    private:
        Node* head;
        Node* tail;
        size_t size_;

        void clear() {
            while (head != nullptr) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            tail = nullptr;
            size_ = 0;
        }

        void copyFrom(const PQueue& other) {
            Node* current = other.head;
            while (current != nullptr) {
                push(current->value);
                current = current->next;
            }
        }

    public:
        PQueue() : head(nullptr), tail(nullptr), size_(0) {}

        PQueue(initializer_list<T> init) : head(nullptr), tail(nullptr), size_(0) {
            for (const T& val : init) {
                push(val);
            }
        }

        PQueue(const PQueue& other) : head(nullptr), tail(nullptr), size_(0) {
            copyFrom(other);
        }

        PQueue& operator=(const PQueue& other) {
            if (this != &other) {
                clear();
                copyFrom(other);
            }
            return *this;
        }

        PQueue(PQueue&& other) noexcept 
            : head(other.head), tail(other.tail), size_(other.size_) {
            other.head = nullptr;
            other.tail = nullptr;
            other.size_ = 0;
        }

        PQueue& operator=(PQueue&& other) noexcept {
            if (this != &other) {
                clear();
                head = other.head;
                tail = other.tail;
                size_ = other.size_;
                other.head = nullptr;
                other.tail = nullptr;
                other.size_ = 0;
            }
            return *this;
        }

        ~PQueue() {
            clear();
        }

        void push(const T& value) {
            Node* newNode = new Node(value);
            
            if (head == nullptr) {
                head = tail = newNode;
            } else if (value > head->value) {
                newNode->next = head;
                head->prev = newNode;
                head = newNode;
            } else {
                Node* current = head;
                while (current->next != nullptr && current->next->value >= value) {
                    current = current->next;
                }
                
                newNode->next = current->next;
                newNode->prev = current;
                
                if (current->next != nullptr) {
                    current->next->prev = newNode;
                } else {
                    tail = newNode;
                }
                current->next = newNode;
            }
            size_++;
        }

        void pop() {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            
            Node* temp = head;
            head = head->next;
            
            if (head != nullptr) {
                head->prev = nullptr;
            } else {
                tail = nullptr;
            }
            
            delete temp;
            size_--;
        }

        T& front() {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            return head->value;
        }

        const T& front() const {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            return head->value;
        }

        T& back() {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            return tail->value;
        }

        const T& back() const {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            return tail->value;
        }

        bool empty() const {
            return size_ == 0;
        }

        size_t size() const {
            return size_;
        }

        T& operator[](size_t index) {
            if (index >= size_) {
                throw out_of_range("Index out of range");
            }
            
            Node* current = head;
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }
            return current->value;
        }

        const T& operator[](size_t index) const {
            if (index >= size_) {
                throw out_of_range("Index out of range");
            }
            
            Node* current = head;
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }
            return current->value;
        }

        void insert(size_t index, const T& value) {
            if (index > size_) {
                throw out_of_range("Index out of range");
            }
            
            if (index == 0) {
                Node* newNode = new Node(value, head);
                if (head != nullptr) {
                    head->prev = newNode;
                } else {
                    tail = newNode;
                }
                head = newNode;
            } else if (index == size_) {
                push(value);
                return;
            } else {
                Node* current = head;
                for (size_t i = 0; i < index - 1; ++i) {
                    current = current->next;
                }
                
                Node* newNode = new Node(value, current->next, current);
                current->next->prev = newNode;
                current->next = newNode;
            }
            size_++;
        }

        void erase(size_t index) {
            if (index >= size_) {
                throw out_of_range("Index out of range");
            }
            
            if (index == 0) {
                pop();
                return; 
            } else if (index == size_ - 1) {
                Node* temp = tail;
                tail = tail->prev;
                if (tail != nullptr) {
                    tail->next = nullptr;
                } else {
                    head = nullptr;
                }
                delete temp;
            } else {
                Node* current = head;
                for (size_t i = 0; i < index; ++i) {
                    current = current->next;
                }
                
                current->prev->next = current->next;
                current->next->prev = current->prev;
                delete current;
            }
            size_--;
        }

        void pop_back() {
            if (empty()) {
                throw out_of_range("Queue is empty");
            }
            
            if (head == tail) {
                delete head;
                head = tail = nullptr;
            } else {
                Node* temp = tail;
                tail = tail->prev;
                tail->next = nullptr;
                delete temp;
            }
            size_--;
        }

        void print() const {
            Node* current = head;
            cout << "Queue (highest priority first): ";
            while (current != nullptr) {
                cout << current->value << " ";
                current = current->next;
            }
            cout << endl;
        }
    };
} 

void demonstrateInt() {
    cout << "\n=== Demonstration for int ===" << endl;
    containers::PQueue<int> pq;
    
    pq.push(10);
    pq.push(30);
    pq.push(20);
    pq.push(40);
    cout << "After pushes: ";
    pq.print();
    
    cout << "Front (highest priority): " << pq.front() << endl;
    cout << "Back (lowest priority): " << pq.back() << endl;
    
    cout << "Element at index 2: " << pq[2] << endl;
    
    pq.insert(2, 25);
    cout << "After insert 25 at index 2: ";
    pq.print();
    
    pq.erase(1);
    cout << "After erase at index 1: ";
    pq.print();
    
    pq.pop();
    cout << "After pop (remove highest): ";
    pq.print();
    
    pq.pop_back();
    cout << "After pop_back (remove lowest): ";
    pq.print();
}

void demonstrateDouble() {
    cout << "\n=== Demonstration for double ===" << endl;
    containers::PQueue<double> pq = {3.14, 1.41, 2.71, 0.99};
    
    cout << "Initial queue: ";
    pq.print();
    
    pq.push(1.99);
    cout << "After push 1.99: ";
    pq.print();
    
    cout << "Size: " << pq.size() << endl;
    cout << "Is empty: " << (pq.empty() ? "true" : "false") << endl;
}

void demonstrateString() {
    cout << "\n=== Demonstration for string ===" << endl;
    containers::PQueue<string> pq;
    
    pq.push("banana");
    pq.push("apple");
    pq.push("cherry");
    pq.push("date");
    
    cout << "String queue (lexicographic order): ";
    pq.print();
    
    containers::PQueue<string> pq2 = pq;
    cout << "Copy constructed: ";
    pq2.print();
    
    containers::PQueue<string> pq3 = move(pq);
    cout << "Move constructed: ";
    pq3.print();
    cout << "Original after move (should be empty): ";
    pq.print();
}

void menu() {
    containers::PQueue<int> pq;
    int choice;
    int value;
    size_t index;
    
    do {
        cout << "\n=== Priority Queue Menu ===" << endl;
        cout << "1. Push element" << endl;
        cout << "2. Pop highest" << endl;
        cout << "3. Pop lowest" << endl;
        cout << "4. Insert at index" << endl;
        cout << "5. Erase at index" << endl;
        cout << "6. Access front" << endl;
        cout << "7. Access back" << endl;
        cout << "8. Access by index" << endl;
        cout << "9. Get size" << endl;
        cout << "10. Check if empty" << endl;
        cout << "11. Print queue" << endl;
        cout << "12. Clear queue" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        try {
            switch (choice) {
                case 1:
                    cout << "Enter value to push: ";
                    cin >> value;
                    pq.push(value);
                    break;
                    
                case 2:
                    pq.pop();
                    cout << "Highest priority element removed." << endl;
                    break;
                    
                case 3:
                    pq.pop_back();
                    cout << "Lowest priority element removed." << endl;
                    break;
                    
                case 4:
                    cout << "Enter index: ";
                    cin >> index;
                    cout << "Enter value: ";
                    cin >> value;
                    pq.insert(index, value);
                    break;
                    
                case 5:
                    cout << "Enter index to erase: ";
                    cin >> index;
                    pq.erase(index);
                    break;
                    
                case 6:
                    cout << "Front element: " << pq.front() << endl;
                    break;
                    
                case 7:
                    cout << "Back element: " << pq.back() << endl;
                    break;
                    
                case 8:
                    cout << "Enter index: ";
                    cin >> index;
                    cout << "Element at index " << index << ": " << pq[index] << endl;
                    break;
                    
                case 9:
                    cout << "Size: " << pq.size() << endl;
                    break;
                    
                case 10:
                    cout << "Is empty: " << (pq.empty() ? "true" : "false") << endl;
                    break;
                    
                case 11:
                    pq.print();
                    break;
                    
                case 12:
                    while (!pq.empty()) {
                        pq.pop();
                    }
                    cout << "Queue cleared." << endl;
                    break;
                    
                case 0:
                    cout << "Exiting..." << endl;
                    break;
                    
                default:
                    cout << "Invalid choice!" << endl;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        
    } while (choice != 0);
}

int main() {

    demonstrateInt();
    demonstrateDouble();
    demonstrateString();
    
    menu();
    
    return 0;
}