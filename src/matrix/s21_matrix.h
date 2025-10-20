#ifndef S21_MATRIX_H
#define S21_MATRIX_H

#include <iostream>

namespace my_matrix {

constexpr int FAILURE = 0;
constexpr int SUCCESS = 1;

class S21Matrix {
 public:
  S21Matrix() noexcept;
  explicit S21Matrix(int rows, int columns);
  S21Matrix(const S21Matrix& other);
  S21Matrix& operator=(S21Matrix other);
  S21Matrix(S21Matrix&& other);
  ~S21Matrix();

  bool EqMatrix(const S21Matrix& other);
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(const double num) noexcept;
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose() const;
  S21Matrix CalcComplements() const;
  double Determinant() const;
  S21Matrix InverseMatrix() const;

  S21Matrix operator+(const S21Matrix& other);
  S21Matrix operator-(const S21Matrix& other);
  S21Matrix operator*(const S21Matrix& other) const;
  S21Matrix operator*(const double num) noexcept;

  bool operator==(const S21Matrix& other);

  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix& operator-=(const S21Matrix& other);
  S21Matrix& operator*=(const S21Matrix& other);
  S21Matrix& operator*=(const double num) noexcept;
  const double& operator()(int i, int j) const;
  double& operator()(int i, int j);

  friend std::ostream& operator<<(std::ostream& to, const S21Matrix& from);

  int getRows() const noexcept;
  int getCols() const noexcept;
  double getEps() const noexcept;

  void setRows(int rows);
  void setCols(int cols);

  bool empty() const noexcept;

  friend void swap(S21Matrix& a, S21Matrix& b) noexcept;

 protected:
  int rows_, cols_;
  double** matrix_;

  const double EPS = 1e-7;

  S21Matrix getMinorDet(int row, int col, const S21Matrix& matrix) const;
};

void swap(S21Matrix& a, S21Matrix& b) noexcept;

}  // namespace my_matrix

#endif