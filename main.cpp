// main.cpp
// Driver program for Lab 11 - Matrix Operations

#include <iostream>
#include <string>
#include <fstream>
#include <limits> 
#include "Matrix.h"

using namespace std;

// --- Free Functions ---

// swaps two rows of a *copy* of a matrix
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1) {
    cout << "Swapping rows " << r1 << " and " << r2 << "..." << endl;
    m.swapRows(r1, r2); // call the class's member function on the copy
    return m;           // return the modified copy
}

// swaps two columns of a *copy* of a matrix
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1) {
    cout << "Swapping columns " << c1 << " and " << c2 << "..." << endl;
    m.swapCols(c1, c2); // call the class's member function on the copy
    return m;           // return the modified copy
}

// updates an element of a *copy* of a matrix
Matrix updateElement(Matrix m, int r = 0, int c = 0, int val = 100) {
    cout << "Updating element [" << r << "][" << c << "] to " << val << "..." << endl;
    m.updateElement(r, c, val); // call the class's member function on the copy
    return m;                   // return the modified copy
}


// --- Main Program ---
int main() {
    string filename;
    cout << "Enter the name of the input file: ";
    cin >> filename;

    ifstream inFile(filename.c_str());
    if (!inFile) {
        cerr << "Error: Could not open file '" << filename << "'" << endl;
        return 1; // exit with an error code
    }

    int N;
    inFile >> N; // read the size N

    // create two matrix objects of size N
    Matrix A(N);
    Matrix B(N);

    // --- Task 1: Reading and Displaying Matrices ---
    cout << "\n--- Task 1: Reading and Displaying Matrices ---" << endl;
    A.readFromFile(inFile);
    B.readFromFile(inFile);
    inFile.close();

    cout << "\nMatrix A:" << endl;
    A.display();

    cout << "\nMatrix B:" << endl;
    B.display();

    // --- Task 2: Matrix Addition ---
    cout << "\n--- Task 2: Matrix Addition (A + B) ---" << endl;
    Matrix C = A + B;
    C.display();

    // --- Task 3: Matrix Multiplication ---
    cout << "\n--- Task 3: Matrix Multiplication (A * B) ---" << endl;
    Matrix D = A * B;
    D.display();

    // --- Task 4: Diagonal Sums (of Matrix A) ---
    cout << "\n--- Task 4: Diagonal Sums (of Matrix A) ---" << endl;
    int mainDiagSum = A.getMainDiagonalSum();
    int secDiagSum = A.getSecondaryDiagonalSum();
    cout << "Sum of main diagonal: " << mainDiagSum << endl;
    cout << "Sum of secondary diagonal: " << secDiagSum << endl;
    cout << "Total sum of diagonals: " << (mainDiagSum + secDiagSum) << endl;


    // --- Task 5: Swap Rows (on Matrix A) ---
    cout << "\n--- Task 5: Swap Rows (on Matrix A) ---" << endl;
    // using default parameters (rows 0 and 1)
    cout << "Calling with default arguments (0 and 1):" << endl;
    Matrix A_row_swapped_default = swapRows(A);
    A_row_swapped_default.display();

    // using user-specified parameters
    int r1, r2;
    cout << "\nNow, enter two row indices to swap (e.g., '1 2'): ";
    
    // validation loop
    int matrixSize = A.getSize(); // get size for boundary check
    while (!(cin >> r1 >> r2) || r1 < 0 || r1 >= matrixSize || r2 < 0 || r2 >= matrixSize) {
        if (cin.fail()) {
            cout << "Invalid input. Please enter numbers only." << endl;
            cin.clear(); // clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
        } else {
            cout << "Invalid indices. Must be between 0 and " << (matrixSize - 1) << "." << endl;
        }
        cout << "Please re-enter two row indices (e.g., '1 2'): ";
    }
    
    Matrix A_row_swapped_custom = swapRows(A, r1, r2);
    A_row_swapped_custom.display();

    cout << "\nOriginal Matrix A (should be unchanged):" << endl;
    A.display();


    // --- Task 6: Swap Columns (on Matrix B) ---
    cout << "\n--- Task 6: Swap Columns (on Matrix B) ---" << endl;
    // using default parameters (cols 0 and 1)
    cout << "Calling with default arguments (0 and 1):" << endl;
    Matrix B_col_swapped_default = swapCols(B);
    B_col_swapped_default.display();

    // using user-specified parameters
    int c1, c2;
    cout << "\nNow, enter two column indices to swap (e.g., '1 3'): ";
    
    // validation loop
    while (!(cin >> c1 >> c2) || c1 < 0 || c1 >= matrixSize || c2 < 0 || c2 >= matrixSize) {
        if (cin.fail()) {
            cout << "Invalid input. Please enter numbers only." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cout << "Invalid indices. Must be between 0 and " << (matrixSize - 1) << "." << endl;
        }
        cout << "Please re-enter two column indices (e.g., '1 3'): ";
    }
    
    Matrix B_col_swapped_custom = swapCols(B, c1, c2);
    B_col_swapped_custom.display();


    // --- Task 7: Update Element (on Matrix A) ---
    cout << "\n--- Task 7: Update Element (on Matrix A) ---" << endl;
    // using default parameters (elem [0][0] to 100)
    cout << "Calling with default arguments ([0][0] = 100):" << endl;
    Matrix A_updated_default = updateElement(A);
    A_updated_default.display();

    // using user-specified parameters
    int r, c, val;
    cout << "\nNow, enter a row, column, and new value (e.g., '2 2 999'): ";
    
    // validation loop
    while (!(cin >> r >> c >> val) || r < 0 || r >= matrixSize || c < 0 || c >= matrixSize) {
        if (cin.fail()) {
            cout << "Invalid input. Please enter numbers only." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            // this case is for out-of-bounds row/col
            cout << "Invalid indices. Row/Col must be between 0 and " << (matrixSize - 1) << "." << endl;
        }
        cout << "Please re-enter row, column, and value (e.g., '2 2 999'): ";
    }
    
    Matrix A_updated_custom = updateElement(A, r, c, val);
    A_updated_custom.display();

    cout << "\nOriginal Matrix A (should be unchanged):" << endl;
    A.display();


    return 0;
}
