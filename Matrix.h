// matrix.h
// header file for the matrix class

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <fstream> // for ifstream
#include <string>
#include <iomanip> // for setw

// using standard namespace for clarity
using namespace std;

// create the Matrix class to represent an N x N square matrix
class Matrix {

private:
    // private data members, using 2D vector for the matrix
    vector<vector<int>> data;
    int size;

public:
    // default constructor
    Matrix();

    // constructor that initializes an N x N matrix given n
    Matrix(int n);

    // gets size of matrix
    int getSize() const;

    // reads matrix from open file
    void readFromFile(ifstream& inFile);

    // displays the matrix with aligned columns
    void display() const;

    // --- operator overloading ---

    // overloads + operator for addition
    Matrix operator+(const Matrix& other) const;

    // overloads the * operator for matrix multiplication
    Matrix operator*(const Matrix& other) const;

    // --- member functions for operations ---

    // calculates the sum of the main diagonal
    int getMainDiagonalSum() const;

    // calculates the sum of the secondary diagonal
    int getSecondaryDiagonalSum() const;

    // swaps two specified rows within the matrix
    void swapRows(int r1, int r2);
   
    // swaps two specified columns within the matrix
    void swapCols(int c1, int c2);

    // updates the value of a single element in the matrix
    void updateElement(int r, int c, int val);

private:
    // helper function to check if a row/col index is valid
    bool isValidIndex(int idx) const;
};

#endif // MATRIX_H
