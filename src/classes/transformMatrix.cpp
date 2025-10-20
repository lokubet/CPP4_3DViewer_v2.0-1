
#include "transformMatrix.h"

namespace s21 {
void TransformMatrix::makeTranslation(double dx, double dy, double dz) {
  _translation_matrix *= Factory::makeTranslation(dx, dy, dz);
}

void TransformMatrix::makeRotation(double alpha, double beta, double gamma) {
  _rotation_matrix *= Factory::makeRotation(alpha, beta, gamma);
}

void TransformMatrix::setScale() const {
  // ограничение масштаба - от небольшого положительного числа до 1000
  if (_scale > 1000)
    _scale = 1000;
  else if (_scale < 0)
    _scale = 1e-5;
  // равномерное масштабирование во всех направлениях
  _scale_matrix = Factory::makeScale(_scale, _scale, _scale);
}

// Функция позволяет выполнять динамическую корректировку масштабирования
void TransformMatrix::changeScale(double scale) {
  if (std::fabs(scale) > 1e-5) {
    if (scale > 0)
      _scale += scale - 1;
    else
      _scale += scale;
  }
}

// Функция создает матрицу преобразования, последовательно применяя поворот,
// масштабирование, перемещение, вид и преобразования перспективы
Matrix4 TransformMatrix::getOperations() const {
  // отправная точка - матрица идентичности
  Matrix4 ret = Factory::makeEssential();
  ret = _rotation_matrix;
  setScale();
  ret *= _scale_matrix;
  ret *= _translation_matrix;
  ret *= _view_matrix;
  ret *= _perspective_matrix;

  return ret;
}

// Функция для создания матрицы преобразования, которая представляет вид камеры
// в 3D-пространстве
TransformMatrix TransformMatrix::getLookAt(const Vector &eye,
                                           const Vector &target,
                                           const Vector &up) {
  // расчет направления взгляда
  Vector vz = eye - target;
  vz.normalize();
  // расчет направления камеры
  Vector vx = up * vz;
  vx.normalize();
  // расчет направления вверх для камеры
  Vector vy = (vz) * (vx);
  vy.normalize();

  Matrix4 ret_m;
  ret_m(0, 0) = (vx)(0, 0);
  ret_m(0, 1) = (vx)(1, 0);
  ret_m(0, 2) = (vx)(2, 0);

  ret_m(1, 0) = (vy)(0, 0);
  ret_m(1, 1) = (vy)(1, 0);
  ret_m(1, 2) = (vy)(2, 0);

  ret_m(2, 0) = (vz)(0, 0);
  ret_m(2, 1) = (vz)(1, 0);
  ret_m(2, 2) = (vz)(2, 0);

  ret_m(3, 3) = 1;
  // создаем матрицу перевода, которая эффективно «переносит» мир так, чтобы
  // камера находилась в начале координат
  Matrix4 tmp_m = Factory::makeTranslation(-eye(0, 0), -eye(1, 0), -eye(2, 0));
  // преобразовываем координаты объектов в мировом пространстве в пространство
  // вида камеры
  _view_matrix = tmp_m * ret_m;

  return *this;
}

// Функция сброса матрицы преобразования перспективы объекта TransformMatrix в
// состояние по умолчанию
void TransformMatrix::unablePerspectiveView() const {
  _perspective_matrix = Factory::makeEssential();
}

}  // namespace s21