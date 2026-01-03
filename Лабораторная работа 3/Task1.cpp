#include <iostream>
#include <string>
#include <utility>

using namespace std;

template <typename T>
class UPtrArr {
private:
    T* ptr;

public:
    UPtrArr() noexcept : ptr(nullptr) {}

    explicit UPtrArr(T* p) noexcept : ptr(p) {}

    UPtrArr(const UPtrArr&) = delete;
    UPtrArr& operator=(const UPtrArr&) = delete;

    UPtrArr(UPtrArr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    UPtrArr& operator=(UPtrArr&& other) noexcept {
        if (this != &other) {
            delete[] ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    ~UPtrArr() {
        delete[] ptr;
    }

    T* release() noexcept {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }

    void reset(T* p = nullptr) noexcept {
        delete[] ptr;
        ptr = p;
    }

    void swap(UPtrArr& other) noexcept {
        std::swap(ptr, other.ptr);
    }

    T* get() const noexcept {
        return ptr;
    }

    T& operator[](size_t index) {
        return ptr[index];
    }

    const T& operator[](size_t index) const {
        return ptr[index];
    }

    explicit operator bool() const noexcept {
        return ptr != nullptr;
    }

    void clear() noexcept {
        delete[] ptr;
        ptr = nullptr;
    }

    T* operator->() const noexcept {
        return ptr;
    }
};

template <>
class UPtrArr<void> {
    UPtrArr() = delete;
};

template <typename T>
UPtrArr<T> make_uptrarr(size_t size) {
    return UPtrArr<T>(new T[size]);
}

template <typename T>
void printArray(const UPtrArr<T>& arr, size_t size, const string& typeName) {
    cout << typeName << " array: ";
    if (arr) {
        for (size_t i = 0; i < size; ++i) {
            cout << arr[i] << " ";
        }
    } else {
        cout << "(empty)";
    }
    cout << endl;
}

template <typename T>
void demonstrateType(const string& typeName) {
    size_t size;
    cout << "\n=== Demonstration for " << typeName << " type ===" << endl;
    
    cout << "Enter array size: ";
    cin >> size;
    
    UPtrArr<T> arr = make_uptrarr<T>(size);
    
    cout << "Enter " << size << " elements: ";
    for (size_t i = 0; i < size; ++i) {
        cin >> arr[i];
    }
    
    printArray(arr, size, typeName);
    
    cout << "\n1. Testing operator bool: ";
    cout << (arr ? "not empty" : "empty") << endl;
    
    cout << "2. get() method: " << arr.get() << " (address)" << endl;
    
    cout << "3. Modifying element (index 0): ";
    T newValue;
    cout << "Enter new value: ";
    cin >> newValue;
    arr[0] = newValue;
    printArray(arr, size, typeName);
    
    cout << "4. release() method and creating new pointer:" << endl;
    T* rawPtr = arr.release();
    cout << "   State after release: ";
    printArray(arr, size, typeName);
    
    UPtrArr<T> arr2(rawPtr);
    cout << "   New pointer created from raw pointer" << endl;
    printArray(arr2, size, typeName);
    
    cout << "5. swap() method:" << endl;
    UPtrArr<T> arr3 = make_uptrarr<T>(2);
    arr3[0] = T{};
    arr3[1] = T{};
    cout << "   Before swap - arr2: ";
    printArray(arr2, size, typeName);
    cout << "   Before swap - arr3: ";
    printArray(arr3, 2, "temporary");
    arr2.swap(arr3);
    cout << "   After swap - arr2: ";
    printArray(arr2, 2, typeName);
    cout << "   After swap - arr3: ";
    printArray(arr3, size, typeName);
    
    cout << "6. reset() method:" << endl;
    arr3.reset(new T[3]{T{}, T{}, T{}});
    cout << "   After reset with new array of 3 elements: ";
    printArray(arr3, 3, typeName);
    
    cout << "7. clear() method:" << endl;
    arr3.clear();
    cout << "   After clear: ";
    printArray(arr3, 3, typeName);
    
    cout << "8. Move semantics:" << endl;
    UPtrArr<T> arr4 = std::move(arr2);
    cout << "   After moving arr2 to arr4:" << endl;
    cout << "   arr2: ";
    printArray(arr2, 2, typeName);
    cout << "   arr4: ";
    printArray(arr4, 2, typeName);
    
    cin.ignore();
}

void showMenu() {
    cout << "\n========== MENU ==========" << endl;
    cout << "1. Demonstrate for int" << endl;
    cout << "2. Demonstrate for double" << endl;
    cout << "3. Demonstrate for string" << endl;
    cout << "4. Exit" << endl;
    cout << "Choose option: ";
}

int main() {
    int choice;
    
    do {
        showMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                demonstrateType<int>("int");
                break;
            case 2:
                demonstrateType<double>("double");
                break;
            case 3:
                demonstrateType<string>("string");
                break;
            case 4:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);
    
    return 0;
}