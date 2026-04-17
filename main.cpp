#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>
using namespace std;

class HomeworkException : public runtime_error {
public:
    explicit HomeworkException(const string& msg) : runtime_error(msg) {}
};

class MathException : public HomeworkException {
public:
    explicit MathException(const string& msg) : HomeworkException("Math Error: " + msg) {}
};

class NegativeSquareRootException : public MathException {
public:
    NegativeSquareRootException() : MathException("Attempted to calculate the square root of a negative number.") {}
};

class DomainLogicException : public HomeworkException {
public:
    explicit DomainLogicException(const string& msg) : HomeworkException("Logic Error: " + msg) {}
};

class MatrixException : public DomainLogicException {
public:
    explicit MatrixException(const string& msg) : DomainLogicException("[Matrix] " + msg) {}
};

class IndexOutOfBoundsException : public MatrixException {
public:
    IndexOutOfBoundsException() : MatrixException("Index out of bounds for array or matrix.") {}
};

void calculateSquareRoot(double value) {
    if (value < 0) {
        throw NegativeSquareRootException();
    }
    cout << " > Success: You entered a valid number (" << value << ").\n";
}

void accessMatrixElement(int index, int size) {
    if (index < 0 || index >= size) {
        throw IndexOutOfBoundsException();
    }
    cout << " > Success: You accessed the element at index [" << index << "].\n";
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    cout << "--- INTERACTIVE EXCEPTION TESTING ---\n\n";

    double userNumber;
    cout << "1. Enter a number to calculate its square root (try a negative one): ";
    cin >> userNumber;

    if (cin.fail()) {
        cout << " [!] Input Error: You did not enter a number.\n";
        clearInput();
    }
    else {
        try {
            calculateSquareRoot(userNumber);
        }
        catch (const HomeworkException& e) {
            cout << " [X] EXCEPTION CAUGHT: " << e.what() << "\n";
        }
    }

    cout << "-----------------------------------\n";

    int userIndex;
    int matrixSize = 5;

    cout << "2. We have an array of " << matrixSize << " elements (valid indices 0-4).\n";
    cout << "Enter an index to access an element (try 5 or more): ";
    cin >> userIndex;

    if (cin.fail()) {
        cout << " [!] Input Error: You did not enter a number.\n";
        clearInput();
    }
    else {
        try {
            accessMatrixElement(userIndex, matrixSize);
        }
        catch (const DomainLogicException& e) {
            cout << " [X] EXCEPTION CAUGHT: " << e.what() << "\n";
        }
    }

    cout << "-----------------------------------\n\n";
    cout << "The program has finished. Press Enter to exit...\n";

    clearInput();
    cin.get();

    return 0;
}
