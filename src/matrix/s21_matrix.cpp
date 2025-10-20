#include "s21_matrix.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace my_matrix {

S21Matrix::S21Matrix() noexcept : rows_(0), cols_(0), matrix_(nullptr) {}

S21Matrix::S21Matrix(int rows, int columns)
    : rows_(rows), cols_(columns), matrix_() {
  if (rows_ < 0 || cols_ < 0)
    throw std::length_error("Incorrect size of matrix in int, int contruct.");
  if (rows_) {
    matrix_ = new double *[rows] {};
    if (cols_)
      for (int i = 0; i < rows_; ++i) matrix_[i] = new double[cols_]{};
  }
}

S21Matrix::S21Matrix(const S21Matrix &other)
    : rows_(other.rows_),
      cols_(other.cols_),
      matrix_(new double *[other.rows_] {}) {
  for (int i = 0; i < rows_; ++i) {
    matrix_[i] = new double[cols_]{};
    std::copy_n(other.matrix_[i], cols_, matrix_[i]);
  }
}

S21Matrix::S21Matrix(S21Matrix &&other) : S21Matrix() { swap(*this, other); }

S21Matrix::~S21Matrix() {
  if (matrix_) {
    for (int i = 0; i < rows_; ++i)
      if (matrix_[i]) delete[] matrix_[i];
    delete[] matrix_;
  }
}

bool S21Matrix::EqMatrix(const S21Matrix &other) {
  int e_code = SUCCESS;

  if (rows_ != other.rows_ || cols_ != other.cols_)
    e_code = FAILURE;
  else {
    for (int i = 0; i < rows_ && e_code == SUCCESS; ++i)
      for (int j = 0; j < cols_; ++j)
        if (std::fdim(matrix_[i][j], other.matrix_[i][j]) > EPS)
          e_code = FAILURE;
  }
  return e_code;
}

void S21Matrix::SumMatrix(const S21Matrix &other) {
  if (rows_ != other.rows_ || cols_ != other.cols_)
    throw std::logic_error("Incorrect size of matrixes in SumMatrix");

  for (int i = 0; i < rows_; ++i)
    for (int j = 0; j < cols_; ++j) matrix_[i][j] += other.matrix_[i][j];
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  if (rows_ != other.rows_ || cols_ != other.cols_)
    throw std::logic_error("Incorrect size of matrixes in SubMatrix");

  for (int i = 0; i < rows_; ++i)
    for (int j = 0; j < cols_; ++j) matrix_[i][j] -= other.matrix_[i][j];
}

void S21Matrix::MulNumber(const double num) noexcept {
  for (int i = 0; i < rows_; ++i)
    for (int j = 0; j < cols_; ++j) matrix_[i][j] *= num;
}

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (cols_ != other.rows_)
    throw std::logic_error("Incorrect size of matrixes in MulMatrix");

  S21Matrix tmp(rows_, other.cols_);

  if (!empty() && !other.empty()) {
    for (int i = 0; i < rows_; ++i)
      for (int j = 0; j < other.cols_; ++j)
        for (int k = 0; k < cols_; ++k)
          tmp.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
  }

  *this = std::move(tmp);
}

S21Matrix S21Matrix::Transpose() const {
  S21Matrix result(cols_, rows_);

  for (int i = 0; i < cols_; ++i)
    for (int j = 0; j < rows_; ++j) result(i, j) = (*this)(j, i);

  return result;
}

S21Matrix S21Matrix::getMinorDet(int row, int col,
                                 const S21Matrix &matrix) const {
  S21Matrix ret(matrix.getRows() - 1, matrix.getCols() - 1);
  for (int i = 0, i_new = 0; i < matrix.getRows(); ++i) {
    if (i == row) continue;
    for (int j = 0, j_new = 0; j < matrix.getCols(); ++j) {
      if (j == col) continue;
      ret.matrix_[i_new][j_new++] = matrix.matrix_[i][j];
    }
    i_new++;
  }
  return ret;
}

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_)
    throw std::logic_error("In CalcComplements non quadratic matrix.");

  S21Matrix res(rows_, cols_);
  for (int i = 0; i < rows_; ++i)
    for (int j = 0; j < cols_; ++j) {
      S21Matrix tmp = getMinorDet(i, j, *this);
      double tmp_det = tmp.Determinant();
      res.matrix_[i][j] = (((i + j) & 1) ? -1 : 1) * tmp_det;
    }

  return res;
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_)
    throw std::logic_error("In Determinant non quadratic matrix.");

  double ret_value = 1.0;

  if (!(*this).empty()) {
    S21Matrix prompt(*this);

    for (int i = 0; i < rows_; ++i) {
      int ind = i;

      for (int j = i + 1; j < rows_; ++j)
        if (fabs(matrix_[ind][i]) < fabs(matrix_[j][i])) ind = j;

      if (fabs(matrix_[ind][i]) < EPS) {
        ret_value = 0.0;
        break;
      }

      std::swap(prompt.matrix_[ind], prompt.matrix_[i]);
      if (ind != i) ret_value *= -1;

      ret_value *= prompt.matrix_[i][i];

      for (int j = i + 1; j < rows_; ++j) {
        double coeff = prompt.matrix_[j][i] / prompt.matrix_[i][i];
        for (int k = i; k < cols_; ++k)
          prompt.matrix_[j][k] -= prompt.matrix_[i][k] * coeff;
      }
    }
  }
  return ret_value;
}

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_)
    throw std::logic_error("In InverseMatrix non quadratic matrix.");

  double det_this = this->Determinant();
  if (fabs(det_this) < EPS)
    throw std::logic_error("In InverseMatrix determinant is zero.");
  return Transpose().CalcComplements() * (1 / det_this);
}

S21Matrix &S21Matrix::operator=(S21Matrix other) {
  swap(*this, other);
  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  S21Matrix result = *this;
  result.SumMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  S21Matrix result = *this;
  result.SubMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const S21Matrix &other) const {
  S21Matrix result = *this;
  result.MulMatrix(other);
  return result;
}

S21Matrix S21Matrix::operator*(const double num) noexcept {
  S21Matrix result = *this;
  result.MulNumber(num);
  return result;
}

bool S21Matrix::operator==(const S21Matrix &other) { return EqMatrix(other); }

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  SumMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  SubMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  MulMatrix(other);
  return *this;
}

S21Matrix &S21Matrix::operator*=(const double num) noexcept {
  MulNumber(num);
  return *this;
}

double &S21Matrix::operator()(int i, int j) {
  if (i < 0 || i > rows_ || j < 0 || j > cols_)
    throw std::out_of_range("In operator S21Matrix() incorrect indexes.");
  return matrix_[i][j];
}

const double &S21Matrix::operator()(int i, int j) const {
  if (i < 0 || i > rows_ || j < 0 || j > cols_)
    throw std::out_of_range("In operator S21Matrix() incorrect indexes.");
  return matrix_[i][j];
}

int S21Matrix::getRows() const noexcept { return rows_; }

int S21Matrix::getCols() const noexcept { return cols_; }

double S21Matrix::getEps() const noexcept { return EPS; }

void S21Matrix::setRows(int rows) {
  if (rows < 0) throw std::logic_error("Incorrect size of matrix in setRows.");

  S21Matrix result(rows, this->cols_);

  int number_of_rows = this->rows_ > rows ? rows : this->rows_;

  for (int i = 0; i < number_of_rows; ++i)
    std::copy_n(matrix_[i], this->cols_, result.matrix_[i]);

  *this = result;
}

void S21Matrix::setCols(int cols) {
  if (cols < 0) throw std::logic_error("Incorrect size of matrix in setCols.");

  S21Matrix result(this->rows_, cols);
  size_t size_of_row = cols > this->cols_ ? this->cols_ : cols;

  for (int i = 0; i < this->rows_; ++i)
    std::copy_n(matrix_[i], size_of_row, result.matrix_[i]);

  swap(*this, result);
}

bool S21Matrix::empty() const noexcept {
  return matrix_ && rows_ && cols_ ? false : true;
}

std::ostream &operator<<(std::ostream &to, const S21Matrix &from) {
  for (int i = 0; i < from.rows_; ++i) {
    for (int j = 0; j < from.cols_; ++j) to << from.matrix_[i][j] << "   ";
    to << std::endl;
  }
  return to;
}

void swap(S21Matrix &a, S21Matrix &b) noexcept {
  using std::swap;

  swap(a.matrix_, b.matrix_);
  swap(a.rows_, b.rows_);
  swap(a.cols_, b.cols_);
}

}  // namespace my_matrix