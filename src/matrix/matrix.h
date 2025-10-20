#ifndef MATRIX_4X4_H
#define MATRIX_4X4_H

#include <cmath>
#include <utility>

#include "s21_matrix.h"
#include "vector.h"

namespace s21 {
using namespace my_matrix;
class Matrix4 {
 public:
  Matrix4() : _matrix(4, 4) {}
  Matrix4(const Matrix4& m) : _matrix(m._matrix) {}
  Matrix4(Matrix4&& m) : _matrix(m._matrix) {}

  friend void swap(Matrix4& m, Matrix4& other);

  Matrix4& operator=(Matrix4 other) {
    my_matrix::swap(this->_matrix, other._matrix);
    return *this;
  }

  Matrix4& operator=(S21Matrix other) {
    my_matrix::swap(_matrix, other);
    return *this;
  }

  friend std::ostream& operator<<(std::ostream& to, const Matrix4& from);

  S21Matrix& getMatrix() { return _matrix; }
  const S21Matrix& getMatrix() const { return _matrix; }

  Vector operator*(const Vector& v) const {
    Vector ret_v;
    ret_v.getMatrix() = _matrix * v.getMatrix();
    return ret_v;
  }

  Matrix4 operator*(const Matrix4& m) const {
    Matrix4 ret_m;
    ret_m.getMatrix() = _matrix * m.getMatrix();
    return ret_m;
  }

  Matrix4 operator*=(const Matrix4& m) {
    _matrix = m._matrix * _matrix;
    return *this;
  }

  Matrix4 operator+(const Matrix4& m) {
    _matrix += m._matrix;
    return *this;
  }

  Matrix4 operator+=(const Matrix4& m) {
    _matrix += m._matrix;
    return *this;
  }

  double& operator()(int i, int j) { return _matrix(i, j); }
  const double& operator()(int i, int j) const { return _matrix(i, j); }

  double getLength() {
    return std::hypot(_matrix(0, 0), _matrix(1, 1), _matrix(2, 2));
  }

  Matrix4& normalize() {
    auto length = getLength();

    _matrix(0, 0) /= length;
    _matrix(1, 1) /= length;
    _matrix(2, 2) /= length;

    return *this;
  }

 private:
  S21Matrix _matrix;
};

inline void swap(Matrix4& m, Matrix4& other) {
  my_matrix::swap(m._matrix, other._matrix);
}

inline std::ostream& operator<<(std::ostream& to, const Matrix4& from) {
  return to << (from.getMatrix());
}
}  // namespace s21

#endif