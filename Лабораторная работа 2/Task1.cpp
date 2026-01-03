#include <iostream>
#include <windows.h>
#include <cmath>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <cstdlib>  

using namespace std;

class CustomException : public exception {
private:
    string errorMessage;
    double errorValue;
    int errorCode;
    
public:
    CustomException(const string& message, double value, int code) : errorMessage(message), errorValue(value), errorCode(code) {}
    
    const char* what() const noexcept override {
        static string fullMessage;
        fullMessage = "Error " + to_string(errorCode) + ": " + errorMessage + " (problem value: " + to_string(errorValue) + ")";
        return fullMessage.c_str();
    }
    
    double getErrorValue() const { return errorValue; }
    int getErrorCode() const { return errorCode; }
    string getErrorMessage() const { return errorMessage; }
};

double calculate_Z1(const double& m) {
    try {
        if (m * m - 4 < 0) {
            throw CustomException("Negative value under square root m^2-4", m, 1001);
        }
        
        double sqrt_m2_minus_4 = sqrt(m * m - 4);
        
        double inner_sqrt_expr = 2 * m + 2 * sqrt_m2_minus_4;
        if (inner_sqrt_expr < 0) {
            throw CustomException("Negative value under outer square root in numerator", m, 1002);
        }
        
        double numerator = sqrt(inner_sqrt_expr);
        
        double denominator = m + sqrt_m2_minus_4 + 2;
        
        if (denominator == 0) {
            throw CustomException("Division by zero in Z1", m, 1003);
        }
        
        double Z1 = numerator / denominator;
        return Z1;
    }
    catch (const CustomException& e) {
        throw;
    }
    catch (const exception& e) {
        throw CustomException("Unexpected error calculating Z1: " + string(e.what()), m, 9999);
    }
}

double calculate_Z2(const double& m) {
    try {
        if (m + 2 < 0) {
            throw CustomException("Negative value under square root m+2", m, 2001);
        }
        
        double sqrt_m_plus_2 = sqrt(m + 2);
        if (sqrt_m_plus_2 == 0) {
            throw CustomException("Division by zero in Z2 (square root of m+2 equals 0)", m, 2002);
        }
        
        double Z2 = 1.0 / sqrt_m_plus_2;
        return Z2;
    }
    catch (const CustomException& e) {
        throw;
    }
    catch (const exception& e) {
        throw CustomException("Unexpected error calculating Z2: " + string(e.what()), m, 9999);
    }
}

void testCalculation(double m) {
    cout << fixed << setprecision(6);
    cout << "\nTest with parameter: m = " << m << endl;
    cout << "----------------------------------------" << endl;
    
    try {
        double Z1 = calculate_Z1(m);
        double Z2 = calculate_Z2(m);
        
        cout << "Z1 = " << Z1 << endl;
        cout << "Z2 = " << Z2 << endl;
        
        const double EPSILON = 1e-6;
        if (abs(Z1 - Z2) < EPSILON) {
            cout << "Z1 and Z2 are approximately equal" << endl;
        } else {
            cout << "Z1 and Z2 differ by " << abs(Z1 - Z2) << endl;
        }
    }
    catch (const CustomException& e) {
        cout << "Caught custom exception: " << e.what() << endl;
        cout << "  Error code: " << e.getErrorCode() << ", Value: " << e.getErrorValue() << endl;
    }
    catch (const exception& e) {
        cout << "✗ Caught standard exception: " << e.what() << endl;
    }
    catch (...) {
        cout << "✗ Caught unknown exception" << endl;
    }
}

void demonstrateEquality() {
    cout << "\n========================================" << endl;
    cout << "Mathematical proof of Z1 and Z2 equality:" << endl;
    cout << "========================================" << endl;
    cout << "Given:" << endl;
    cout << "Z1 = sqrt(2m + 2*sqrt(m^2 - 4)) / (m + sqrt(m^2 - 4) + 2)" << endl;
    cout << "Z2 = 1 / sqrt(m + 2)" << endl;
    cout << "\nProof that Z1 = Z2 for m >= 2:" << endl;
    cout << "1. Multiply numerator and denominator of Z1 by (m + sqrt(m^2 - 4) - 2):" << endl;
    cout << "2. Get: Z1 = sqrt((m + sqrt(m^2 - 4) - 2) / (m + 2))" << endl;
    cout << "3. After simplification: Z1 = 1 / sqrt(m + 2)" << endl;
    cout << "4. Which equals Z2" << endl;
    cout << "========================================\n" << endl;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    
    cout << "Program for calculating Z1 and Z2 expressions" << endl;
    cout << "========================================" << endl;
    cout << "Formulas:" << endl;
    cout << "Z1 = sqrt(2m + 2*sqrt(m^2 - 4)) / (m + sqrt(m^2 - 4) + 2)" << endl;
    cout << "Z2 = 1 / sqrt(m + 2)" << endl;
    cout << "========================================" << endl;
    
    demonstrateEquality();
    
    cout << "Test 1: Valid values (m = 3)" << endl;
    testCalculation(3.0);
    
    cout << "\nTest 2: Boundary value (m = 2)" << endl;
    testCalculation(2.0);
    
    cout << "\nTest 3: m = 4" << endl;
    testCalculation(4.0);
    
    cout << "\nTest 4: m = 10" << endl;
    testCalculation(10.0);
    
    cout << "\nTest 5: m = 2.5" << endl;
    testCalculation(2.5);
    
    cout << "\nTest 6: Invalid value (m = 1, m^2-4 < 0)" << endl;
    testCalculation(1.0);
    
    cout << "\nTest 7: Invalid value (m = -1, m^2-4 < 0 and m+2 > 0)" << endl;
    testCalculation(-1.0);
    
    cout << "\nTest 8: Invalid value (m = -3, m+2 < 0)" << endl;
    testCalculation(-3.0);
    
    cout << "\n========================================" << endl;
    cout << "Demonstration of user input functionality" << endl;
    
    double user_m;
    cout << "\nEnter value for m: ";
    cin >> user_m;
    
    testCalculation(user_m);
    
    return 0;
}