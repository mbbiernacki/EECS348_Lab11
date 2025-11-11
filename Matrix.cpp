// matrix.cpp
// implementation file for the matrix class

#include "Matrix.h"
#include <stdexcept> // for runtime_error

using namespace std; // use the standard namespace

// default constructor
Matrix::Matrix() : size(0) {
    // creates an empty matrix
}

// constructor to initialize an N x N matrix (filled with 0s)
Matrix::Matrix(int n) : size(n) {
    // resize the outer vector to N (rows)
    // and initialize each inner vector to size N (cols) with a value of 0
    data.resize(size, vector<int>(size, 0));
}

// gets the size (N) of the matrix
int Matrix::getSize() const {
    return size;
}

// reads matrix data from an open file stream
void Matrix::readFromFile(ifstream& inFile) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            // read one integer from the file into the correct cell
            if (!(inFile >> data[i][j])) {
                // handle potential read error (eg, end of file)
                cerr << "Error reading matrix data from file" << endl;
                return;
            }
        }
    }
}

// displays the matrix with aligned columns
void Matrix::display() const {
    if (size == 0) {
        cout << "[Empty Matrix]" << endl;
        return;
    }

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            // setw(6) sets the width for the next item to 6 characters
            // this ensures columns line up
            cout << setw(6) << data[i][j] << " ";
        }
        cout << endl; // newline after each row
    }
}

// overloads the + operator for matrix addition
Matrix Matrix::operator+(const Matrix& other) const {
    // check for compatibility
    if (this->size != other.size) {
        throw runtime_error("Matrices must be the same size to add");
    }

    // create a new matrix to store the result
    Matrix result(size);

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result.data[i][j] = this->data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// overloads the * operator for matrix multiplication
Matrix Matrix::operator*(const Matrix& other) const {
    // check for compatibility
    if (this->size != other.size) {
        throw runtime_error("Matrices must be the same size to multiply");
    }

    Matrix result(size); // initialize result matrix to all zeros

    // standard matrix multiplication algorithm (i, j, k)
    for (int i = 0; i < size; ++i) { // row of the first matrix (this)
        for (int j = 0; j < size; ++j) { // column of the second matrix (other)
            // calculate the dot product for element [i][j]
            for (int k = 0; k < size; ++k) {
                result.data[i][j] += this->data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

// 

// calculates the sum of the main (top-left to bottom-right) diagonal
int Matrix::getMainDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += data[i][i]; // elements where row == col
    }
    return sum;
}

// calculates the sum of the secondary (top-right to bottom-left) diagonal
int Matrix::getSecondaryDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += data[i][size - 1 - i]; // elements where row + col == size - 1
    }
    return sum;
}

// checks if a row/col index is valid
bool Matrix::isValidIndex(int idx) const {
    return (idx >= 0 && idx < size);
}

// swaps two specified rows
void Matrix::swapRows(int r1, int r2) {
    if (isValidIndex(r1) && isValidIndex(r2)) {
        // vector has a built-in, efficient swap function
        data[r1].swap(data[r2]);
    } else {
        cerr << "Invalid row indices provided for swap" << endl;
    }
}

// swaps two specified columns
void Matrix::swapCols(int c1, int c2) {
    if (isValidIndex(c1) && isValidIndex(c2)) {
        for (int i = 0; i < size; ++i) {
            // swap the element in each row at the specified columns
            swap(data[i][c1], data[i][c2]);
        }
    } else {
        cerr << "Invalid column indices provided for swap" << endl;
    }
}

// updates the value of a single element
void Matrix::updateElement(int r, int c, int val) {
    if (isValidIndex(r) && isValidIndex(c)) {
        data[r][c] = val;
    } else {
        cerr << "Invalid row/column indices provided for update" << endl;
    }
}
