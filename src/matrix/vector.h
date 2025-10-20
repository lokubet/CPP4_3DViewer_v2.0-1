#ifndef VECTOR_4_H
#define VECTOR_4_H

#include <cmath>

#include "s21_matrix.h"

namespace s21 {
using namespace my_matrix;
class Vector {
 public:
  Vector() : _matrix(4, 1) {}
  Vector(double x, double y, double z = 0) : Vector() {
    _matrix(0, 0) = x;
    _matrix(1, 0) = y;
    _matrix(2, 0) = z;
    _matrix(3, 0) = 1;
  }
  Vector(const Vector&) = default;
  Vector(Vector&&) = default;
  Vector operator=(Vector other) {
    std::swap(_matrix, other._matrix);
    return *this;
  }

  bool operator==(const Vector& other) {
    auto eps = 1e-3;
    bool ret_bool = true;
    ret_bool &= std::fdim(_matrix(0, 0), other._matrix(0, 0)) < eps;
    ret_bool &= std::fdim(_matrix(1, 0), other._matrix(1, 0)) < eps;
    return ret_bool;
  }

  bool operator!=(const Vector& other) { return !((*this) == other); }

  S21Matrix& getMatrix() { return _matrix; }
  const S21Matrix& getMatrix() const { return _matrix; }

  double& operator()(int i, int j) { return _matrix(i, j); }
  const double& operator()(int i, int j) const { return _matrix(i, j); }

  Vector operator*(const Vector& other) const {
    Vector ret_v;
    (ret_v)(0, 0) = (*this)(1, 0) * other(2, 0) - (*this)(2, 0) * other(1, 0);
    (ret_v)(1, 0) = (*this)(2, 0) * other(0, 0) - (*this)(0, 0) * other(2, 0);
    (ret_v)(2, 0) = (*this)(0, 0) * other(1, 0) - (*this)(1, 0) * other(0, 0);
    (ret_v)(3, 0) = 1;
    return ret_v;
  }

  Vector operator-(const Vector& other) const {
    Vector ret_v;
    (ret_v)(0, 0) = (*this)(0, 0) - other(0, 0);
    (ret_v)(1, 0) = (*this)(1, 0) - other(1, 0);
    (ret_v)(2, 0) = (*this)(2, 0) - other(2, 0);
    (ret_v)(3, 0) = (*this)(3, 0) - other(3, 0);
    return ret_v;
  }

  Vector operator-=(const Vector& other) {
    (*this)(0, 0) -= other(0, 0);
    (*this)(1, 0) -= other(1, 0);
    (*this)(2, 0) -= other(2, 0);
    (*this)(3, 0) -= other(3, 0);
    return *this;
  }

  Vector operator+(const Vector& other) const {
    Vector ret_v;
    (ret_v)(0, 0) = (*this)(0, 0) + other(0, 0);
    (ret_v)(1, 0) = (*this)(1, 0) + other(1, 0);
    (ret_v)(2, 0) = (*this)(2, 0) + other(2, 0);
    return ret_v;
  }

  Vector operator+=(const Vector& other) {
    (*this)(0, 0) += other(0, 0);
    (*this)(1, 0) += other(1, 0);
    (*this)(2, 0) += other(2, 0);
    return *this;
  }

  friend std::ostream& operator<<(std::ostream& to, const Vector& from);

  double getLength() {
    return std::hypot(_matrix(0, 0), _matrix(1, 0), _matrix(2, 0));
  }

  Vector& normalize() {
    auto length = getLength();

    _matrix(0, 0) /= length;
    _matrix(1, 0) /= length;
    _matrix(2, 0) /= length;

    return *this;
  }

 private:
  S21Matrix _matrix;
};

inline std::ostream& operator<<(std::ostream& to, const Vector& from) {
  return to << (from.getMatrix());
}
}  // namespace s21

#endif