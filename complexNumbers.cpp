/*
* @file complexNumbers.cpp
* @assignment Bp3 2.Proje Ödevi
* @date 24.12.2023
* @author Osman Talha Üzmez -- osmantalha.uzmez@stu.fsm.edu.tr
*/
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>

class Imaginary
{
private:
    double imaginaryPart;

public:
    Imaginary(double imaginary) : imaginaryPart(imaginary) {}

    double getImaginaryPart() const
    {
        return imaginaryPart;
    }

    void setImaginaryPart(double imaginary)
    {
        imaginaryPart = imaginary;
    }
};

class Complex : public Imaginary
{
private:
    double realPart;

public:
    Complex(double real, double imaginary) : Imaginary(imaginary), realPart(real) {}

    double getRealPart() const
    {
        return realPart;
    }

    void setRealPart(double real)
    {
        realPart = real;
    }

    // Karmaşık sayıyı yazdıran fonksiyon
    void printComplexNumber() const
    {
        if (getImaginaryPart() >= 0)
        {
            std::cout << getRealPart() << " + " << getImaginaryPart() << "i" << std::endl;
        }
        else
        {
            std::cout << getRealPart() << " - " << -getImaginaryPart() << "i" << std::endl;
        }
    }

    // Overloading the addition operator
    Complex operator+(const Complex &other) const
    {
        return Complex(realPart + other.getRealPart(), getImaginaryPart() + other.getImaginaryPart());
    }

    // Overloading the subtraction operator
    Complex operator-(const Complex &other) const
    {
        return Complex(realPart - other.getRealPart(), getImaginaryPart() - other.getImaginaryPart());
    }

    // Overloading the multiplication operator
    Complex operator*(const Complex &other) const
    {
        double real = realPart * other.getRealPart() - getImaginaryPart() * other.getImaginaryPart();
        double imaginary = realPart * other.getImaginaryPart() + getImaginaryPart() * other.getRealPart();
        return Complex(real, imaginary);
    }

    // Overloading the division operator
    Complex operator/(const Complex &other) const
    {
        double divisor = other.getRealPart() * other.getRealPart() + other.getImaginaryPart() * other.getImaginaryPart();
        double real = (realPart * other.getRealPart() + getImaginaryPart() * other.getImaginaryPart()) / divisor;
        double imaginary = (getImaginaryPart() * other.getRealPart() - realPart * other.getImaginaryPart()) / divisor;
        return Complex(real, imaginary);
    }

    // Overloading the equality operator
    bool operator==(const Complex &other) const
    {
        return (realPart == other.getRealPart() && getImaginaryPart() == other.getImaginaryPart());
    }

    // Overloading the inequality operator
    bool operator!=(const Complex &other) const
    {
        return !(*this == other);
    }

    // Overloading the assignment operator
    Complex &operator=(const Complex &other)
    {
        if (this != &other)
        {
            realPart = other.getRealPart();
            setImaginaryPart(other.getImaginaryPart());
        }
        return *this;
    }

    // Overloading the compound assignment operators
    Complex &operator+=(const Complex &other)
    {
        realPart += other.getRealPart();
        setImaginaryPart(getImaginaryPart() + other.getImaginaryPart());
        return *this;
    }

    Complex &operator-=(const Complex &other)
    {
        realPart -= other.getRealPart();
        setImaginaryPart(getImaginaryPart() - other.getImaginaryPart());
        return *this;
    }

    Complex &operator*=(const Complex &other)
    {
        double real = realPart * other.getRealPart() - getImaginaryPart() * other.getImaginaryPart();
        double imaginary = realPart * other.getImaginaryPart() + getImaginaryPart() * other.getRealPart();
        realPart = real;
        setImaginaryPart(imaginary);
        return *this;
    }

    Complex &operator/=(const Complex &other)
    {
        double divisor = other.getRealPart() * other.getRealPart() + other.getImaginaryPart() * other.getImaginaryPart();
        double real = (realPart * other.getRealPart() + getImaginaryPart() * other.getImaginaryPart()) / divisor;
        double imaginary = (getImaginaryPart() * other.getRealPart() - realPart * other.getImaginaryPart()) / divisor;
        realPart = real;
        setImaginaryPart(imaginary);
        return *this;
    }

    // Overloading the conjugate operator
    Complex operator~() const
    {
        return Complex(realPart, -getImaginaryPart());
    }

    // Overloading the stream insertion operator
    friend std::ostream &operator<<(std::ostream &out, const Complex &complex);
};

// Overloading the stream insertion operator
std::ostream &operator<<(std::ostream &out, const Complex &complex)
{
    out << complex.getRealPart() << " + " << complex.getImaginaryPart() << "i";
    return out;
}

class Vector
{
private:
    size_t size;

    std::vector<Complex> elements;

public:
    Vector(size_t s) : size(s), elements(s, Complex(0, 0)) {}
    void printVector() const
    {
        std::cout << "[";
        for (size_t i = 0; i < size; ++i)
        {
            elements[i].printComplexNumber();
            if (i != size - 1)
            {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;
    }

    void setElement(size_t index, const Complex &value)
    {
        if (index < size)
        {
            elements[index] = value;
        }
        else
        {
            throw std::out_of_range("Index out of range!");
        }
    }

    // Operator overloads for Vector class
    Complex &operator[](size_t index)
    {
        if (index < size)
        {
            return elements[index];
        }
        else
        {
            throw std::out_of_range("Index out of range!");
        }
    }

    Vector operator+(const Vector &other) const
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vectors must have the same size for addition!");
        }

        Vector result(size);
        for (size_t i = 0; i < size; ++i)
        {
            result.elements[i] = elements[i] + other.elements[i];
        }
        return result;
    }

    Vector operator-(const Vector &other) const
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vectors must have the same size for subtraction!");
        }

        Vector result(size);
        for (size_t i = 0; i < size; ++i)
        {
            result.elements[i] = elements[i] - other.elements[i];
        }
        return result;
    }

    Vector operator*(const Vector &other) const
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vectors must have the same size for multiplication!");
        }

        Vector result(size);
        for (size_t i = 0; i < size; ++i)
        {
            result.elements[i] = elements[i] * other.elements[i];
        }
        return result;
    }

    Vector &operator+=(const Vector &other)
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vectors must have the same size for addition assignment!");
        }

        for (size_t i = 0; i < size; ++i)
        {
            elements[i] += other.elements[i];
        }
        return *this;
    }

    Vector &operator-=(const Vector &other)
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vectors must have the same size for subtraction assignment!");
        }

        for (size_t i = 0; i < size; ++i)
        {
            elements[i] -= other.elements[i];
        }
        return *this;
    }

    Vector &operator=(const Vector &other)
    {
        if (this != &other)
        {
            size = other.size;
            elements = other.elements;
        }
        return *this;
    }

    // Vector sınıfı için çarpma atama operatörü overload'i
    Vector &operator*=(const Vector &other)
    {
        if (size != other.size)
        {
            throw std::invalid_argument("Vector sizes don't match!");
        }

        Complex result(0, 0);
        for (size_t i = 0; i < size; ++i)
        {
            result += elements[i] * other.elements[i];
        }
        elements.clear();
        elements.push_back(result);
        size = 1;

        return *this;
    }

    bool operator==(const Vector &other) const
    {
        if (size != other.size)
        {
            return false;
        }

        for (size_t i = 0; i < size; ++i)
        {
            if (elements[i] != other.elements[i])
            {
                return false;
            }
        }
        return true;
    }
};

class Matrix
{

protected:
    std::vector<std::vector<Complex>> elements;

private:
    size_t row;
    size_t col;

public:
    Matrix(size_t r, size_t c) : row(r), col(c), elements(r, std::vector<Complex>(c, Complex(0, 0))) {}

    void printMatrix() const
    {
        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                elements[i][j].printComplexNumber();
                if (j != col - 1)
                {
                    std::cout << " , ";
                }
            }
            std::cout << std::endl;
        }
    }

    void setElement(size_t rowIndex, size_t colIndex, const Complex &value)
    {
        if (rowIndex < row && colIndex < col)
        {
            elements[rowIndex][colIndex] = value;
        }
        else
        {
            throw std::out_of_range("Index out of range!");
        }
    }

    Complex &operator()(size_t rowIndex, size_t colIndex)
    {
        if (rowIndex < row && colIndex < col)
        {
            return elements[rowIndex][colIndex];
        }
        else
        {
            throw std::out_of_range("Index out of range!");
        }
    }

    Matrix operator+(const Matrix &other) const
    {
        if (row != other.row || col != other.col)
        {
            throw std::invalid_argument("Matrices must have the same dimensions for addition!");
        }

        Matrix result(row, col);
        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                result.elements[i][j] = elements[i][j] + other.elements[i][j];
            }
        }
        return result;
    }

    Matrix operator-(const Matrix &other) const
    {
        if (row != other.row || col != other.col)
        {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction!");
        }

        Matrix result(row, col);
        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                result.elements[i][j] = elements[i][j] - other.elements[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix &other) const
    {
        if (col != other.row)
        {
            throw std::invalid_argument("Matrices cannot be multiplied due to incompatible dimensions!");
        }

        Matrix result(row, other.col);
        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < other.col; ++j)
            {
                Complex sum(0, 0);
                for (size_t k = 0; k < col; ++k)
                {
                    sum += elements[i][k] * other.elements[k][j];
                }
                result.elements[i][j] = sum;
            }
        }
        return result;
    }

    // ... (other operator overloads)

    Matrix &operator+=(const Matrix &other)
    {
        if (row != other.row || col != other.col)
        {
            throw std::invalid_argument("Matrices must have the same dimensions for addition assignment!");
        }

        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                elements[i][j] += other.elements[i][j];
            }
        }
        return *this;
    }

    Matrix &operator-=(const Matrix &other)
    {
        if (row != other.row || col != other.col)
        {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction assignment!");
        }

        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                elements[i][j] -= other.elements[i][j];
            }
        }
        return *this;
    }

    Matrix &operator=(const Matrix &other)
    {
        if (this != &other)
        {
            row = other.row;
            col = other.col;
            elements = other.elements;
        }
        return *this;
    }

    Matrix &operator*=(const Matrix &other)
    {
        if (col != other.row)
        {
            throw std::invalid_argument("Matrices cannot be multiplied!");
        }

        Matrix result(row, other.col);
        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < other.col; ++j)
            {
                Complex sum(0, 0);
                for (size_t k = 0; k < col; ++k)
                {
                    sum += elements[i][k] * other.elements[k][j];
                }
                result.elements[i][j] = sum;
            }
        }
        *this = result;
        return *this;
    }

    // Equality operator overload for Matrix class
    bool operator==(const Matrix &other) const
    {
        if (row != other.row || col != other.col)
        {
            return false;
        }

        for (size_t i = 0; i < row; ++i)
        {
            for (size_t j = 0; j < col; ++j)
            {
                if (elements[i][j] != other.elements[i][j])
                {
                    return false;
                }
            }
        }
        return true;
    }

    Matrix transpose() const
    {
        Matrix result(col, row);
        for (size_t i = 0; i < col; ++i)
        {
            for (size_t j = 0; j < row; ++j)
            {
                result.elements[i][j] = elements[j][i];
            }
        }
        return result;
    }

    double determinant() const
    {
        if (row != col)
        {
            throw std::invalid_argument("Determinant can only be calculated for square matrices!");
        }
        if (row == 1)
        {
            return elements[0][0].getRealPart(); // Birinci dereceden matrisin determinantı
        }
        if (row == 2)
        {
            // İki boyutlu matrisin determinantı
            return elements[0][0].getRealPart() * elements[1][1].getRealPart() -
                   elements[0][1].getRealPart() * elements[1][0].getRealPart();
        }

        double det = 0.0;
        for (size_t i = 0; i < row; ++i)
        {
            // Her sütunun determinantı alınarak matris determinantı hesaplanır
            det += pow(-1, i) * elements[0][i].getRealPart() * minorMatrix(0, i).determinant();
        }
        return det;
    }

    // Minor matrisi elde eden yardımcı metot
    Matrix minorMatrix(size_t rowIdx, size_t colIdx) const
    {
        Matrix result(row - 1, col - 1);
        size_t r = 0, c = 0;
        for (size_t i = 0; i < row; ++i)
        {
            if (i == rowIdx)
            {
                continue;
            }
            c = 0;
            for (size_t j = 0; j < col; ++j)
            {
                if (j == colIdx)
                {
                    continue;
                }
                result.elements[r][c] = elements[i][j];
                ++c;
            }
            ++r;
        }
        return result;
    }
};

class SquareMatrix : public Matrix
{
public:
    SquareMatrix(size_t r) : Matrix(r, r)
    {
        // Kare matris özel yapıcı fonksiyonu
    }
    // SquareMatrix sınıfının fonksiyonları
};

class IdentityMatrix : public SquareMatrix
{
public:
    IdentityMatrix(size_t r) : SquareMatrix(r)
    {
        for (size_t i = 0; i < r; ++i)
        {
            for (size_t j = 0; j < r; ++j)
            {
                if (i == j)
                {
                    elements[i][j] = Complex(1, 0); // Identity matris oluşturma
                }
                else
                {
                    elements[i][j] = Complex(0, 0);
                }
            }
        }
    }
    
};

class TriangleMatrix : public SquareMatrix
{
public:
    TriangleMatrix(size_t size, Complex value) : SquareMatrix(size)
    {
        for (size_t i = 0; i < size; ++i)
        {
            for (size_t j = 0; j < size; ++j)
            {
                if (j < i)
                {
                    elements[i][j] = Complex(0, 0); // Alt üçgeni sıfır yap
                }
                else
                {
                    elements[i][j] = value; // Üst üçgene belirli bir değer ata
                }
            }
        }
    }
};
class LinearAlgebraObject
{
public:
    // Sanal yıkıcı fonksiyon
    virtual ~LinearAlgebraObject() {}

    // Sanal fonksiyonlar - türetilen sınıflar bu fonksiyonları uygulamak zorundadır
    virtual void print() const = 0;                                      // Nesneyi ekrana yazdıran fonksiyon
    virtual size_t getSize() const = 0;                                  // Nesnenin boyutunu döndüren fonksiyon
    virtual bool operator==(const LinearAlgebraObject &other) const = 0; // Eşitlik kontrolü için operatör
};

int main()
{
    Complex number1(3.0, 4.0);
    Complex number2(1.0, 2.0);

    std::cout << "Number1: ";
    number1.printComplexNumber();
    std::cout << "Number2: ";
    number2.printComplexNumber();

    // Addition
    Complex sum = number1 + number2;
    std::cout << "Sum: " << sum << std::endl;

    // Subtraction
    Complex diff = number1 - number2;
    std::cout << "Difference: " << diff << std::endl;

    // Multiplication
    Complex product = number1 * number2;
    std::cout << "Product: " << product << std::endl;

    // Division
    Complex division = number1 / number2;
    std::cout << "Division: " << division << std::endl;

    // Equality
    if (number1 == number2)
    {
        std::cout << "Numbers are equal." << std::endl;
    }
    else
    {
        std::cout << "Numbers are not equal." << std::endl;
    }

    // Inequality
    if (number1 != number2)
    {
        std::cout << "Numbers are not equal." << std::endl;
    }
    else
    {
        std::cout << "Numbers are equal." << std::endl;
    }

    // Assignment
    Complex assigned = number1;
    std::cout << "Assigned Value: " << assigned << std::endl;

    // Compound assignment - Addition
    number1 += number2;
    std::cout << "Compound Addition: " << number1 << std::endl;

    // Compound assignment - Subtraction
    number1 -= number2;
    std::cout << "Compound Subtraction: " << number1 << std::endl;

    // Compound assignment - Multiplication
    number1 *= number2;
    std::cout << "Compound Multiplication: " << number1 << std::endl;

    // Compound assignment - Division
    number1 /= number2;
    std::cout << "Compound Division: " << number1 << std::endl;

    // Conjugate
    Complex conjugate = ~number1;
    std::cout << "Conjugate: " << conjugate << std::endl;

    Complex c1(2.0, 3.0);
    Complex c2(4.0, -1.0);
    Complex c3(-2.5, 0.0);

    Vector vec1(3);
    vec1.setElement(0, c1);
    vec1.setElement(1, c2);
    vec1.setElement(2, c3);

    Vector vec2(3);
    vec2.setElement(0, number1);
    vec2.setElement(1, number2);
    vec2.setElement(2, c1);

    std::cout << "Vector 1: ";
    vec1.printVector();
    std::cout << "Vector 2: ";
    vec2.printVector();

    // Vector addition
    Vector vecSum = vec1 + vec2;
    std::cout << "Vector Sum: ";
    vecSum.printVector();

    // Vector subtraction
    Vector vecDiff = vec1 - vec2;
    std::cout << "Vector Difference: ";
    vecDiff.printVector();

    // Vector addition assignment
    vec1 += vec2;
    std::cout << "Vector 1 after addition assignment: ";
    vec1.printVector();

    // Vector subtraction assignment
    vec1 -= vec2;
    std::cout << "Vector 1 after subtraction assignment: ";
    vec1.printVector();

    Matrix mat1(2, 2);
    mat1.setElement(0, 0, c1);
    mat1.setElement(0, 1, c2);
    mat1.setElement(1, 0, number1);
    mat1.setElement(1, 1, number2);

    Matrix mat2(2, 2);
    mat2.setElement(0, 0, c3);
    mat2.setElement(0, 1, number1);
    mat2.setElement(1, 0, c2);
    mat2.setElement(1, 1, c1);

    std::cout << "\nMatrix 1:\n";
    mat1.printMatrix();
    std::cout << "Matrix 2:\n";
    mat2.printMatrix();

    // Matrix addition
    Matrix matSum = mat1 + mat2;
    std::cout << "Matrix Sum:\n";
    matSum.printMatrix();

    // Matrix subtraction
    Matrix matDiff = mat1 - mat2;
    std::cout << "Matrix Difference:\n";
    matDiff.printMatrix();

    // Matrix addition assignment
    mat1 += mat2;
    std::cout << "Matrix 1 after addition assignment:\n";
    mat1.printMatrix();

    // Matrix subtraction assignment
    mat1 -= mat2;
    std::cout << "Matrix 1 after subtraction assignment:\n";
    mat1.printMatrix();

    Vector result1 = vec1 * vec2;
    std::cout << "Vector Multiplication:\n ";
    result1.printVector();

    std::cout << "\n ";

    Matrix result2 = mat1 * mat2;
    std::cout << "Matrix Multiplication:\n ";
    result2.printMatrix();

    std::cout << "\n ";

    mat2 = mat1;
    std::cout << "Matrix 2 = Matrix 1:\n";
    mat2.printMatrix();

    std::cout << "\n ";

    vec2 = vec1;
    std::cout << "Vector 2 = Vector 1:\n";
    vec2.printVector();
    std::cout << "\n ";

    mat2 *= mat1;
    std::cout << "Matrix 2 *= Matrix 1:\n";
    mat2.printMatrix();
    std::cout << "\n ";

    vec2 *= vec1;
    std::cout << "Vector 2 *= Vector 1:\n";
    vec2.printVector();

    std::cout << "\n";

    if (vec1 == vec2)
    {
        std::cout << " Vectors are equal!\n";
    }
    else
    {
        std::cout << " Vectors are not equal!\n";
    }

    if (mat1 == mat2)
    {
        std::cout << " Matrixes are equal!\n";
    }
    else
    {
        std::cout << " Matrixes are not equal!\n";
    }

    Matrix mat3(2, 2);

    mat3.setElement(0, 0, Complex(2, 3));
    mat3.setElement(0, 1, Complex(4, 1));
    mat3.setElement(1, 0, Complex(5, 2));
    mat3.setElement(1, 1, Complex(1, 6));

    // Transpozunu alma testi
    Matrix transposed = mat3.transpose();
    std::cout << "Transposed Matrix:\n";
    transposed.printMatrix();

    // Determinantı alma testi
    double det = mat3.determinant();
    std::cout << "Determinant of the Matrix: " << det << std::endl;

    SquareMatrix squareMatrix(3);
    std::cout << "Square Matrix:" << std::endl;
    squareMatrix.printMatrix();

    // IdentityMatrix oluşturuldu ve yazdırıldı
    IdentityMatrix identityMatrix(4);
    std::cout << "Identity Matrix:" << std::endl;
    identityMatrix.printMatrix();

    TriangleMatrix triangleMatrix(5, Complex(2, 3)); // 5x5 boyutunda üst üçgeni 2+3i olan bir üçgen matris
    std::cout << "Triangle Matrix:" << std::endl;
    triangleMatrix.printMatrix();
    return 0;
}
