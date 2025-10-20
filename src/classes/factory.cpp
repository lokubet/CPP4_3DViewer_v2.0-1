#include "factory.h"

namespace s21 {
// матрица идентичности - квадратная матрица с единицами на главной диагонали и
// нулями в других местах
Matrix4 Factory::makeEssential() {
  Matrix4 m;
  (m)(0, 0) = 1;
  (m)(1, 1) = 1;
  (m)(2, 2) = 1;
  (m)(3, 3) = 1;
  return m;
}

// Фабричный метод создания 4D-вектора в 3D-пространстве
Vector Factory::makeVector(double x, double y, double z) {
  Vector v;
  (v)(0, 0) = x;
  (v)(1, 0) = y;
  (v)(2, 0) = z;
  (v)(3, 0) = 1;
  return v;
}

// Функция преобразования вектора с помощью заданной матрицы 4x4
Vector Factory::makeVectorTransformed(const Matrix4 &m, const Vector &v) {
  Vector ret_v;
  ret_v.getMatrix() = m.getMatrix() * v.getMatrix();
  return ret_v;
}

// Матрица перемещения для перемещения объекта в трехмерном пространстве на
// указанную величину по осям x, y и z
Matrix4 Factory::makeTranslation(double dx, double dy, double dz) {
  Matrix4 m = makeEssential();
  (m)(0, 3) = dx;
  (m)(1, 3) = dy;
  (m)(2, 3) = dz;
  (m)(3, 3) = 1;
  return m;
}

// Функция создания масштабирующей матрицы с коэффициентами масштабирования по
// осям x, y и z В масштабирующей матрице диагональные элементы представляют
// масштабирующие коэффициенты вдоль каждой оси
Matrix4 Factory::makeScale(double sx, double sy, double sz) {
  Matrix4 m = makeEssential();
  (m)(0, 0) = sx;
  (m)(1, 1) = sy;
  (m)(2, 2) = sz;
  return m;
}

// Функция фабрики для создания матрицы вращения в трехмерном пространстве
Matrix4 Factory::makeRotation(double alfa, double beta, double gamma) {
  Matrix4 m;
  m = ((makeRotationZ(gamma)) *
       ((makeRotationY(beta)) * (makeRotationX(alfa))));
  return m;
}

// Функция генерации матрицы вращения вокруг оси X
Matrix4 Factory::makeRotationX(double degree) {
  Matrix4 m = makeEssential();
  // Если угол поворота близок к нулю, вернуть единичную матрицу
  if (fabs(degree) < m.getMatrix().getEps()) return m;
  // Преобразование из градусов в радианы
  degree *= M_PI / 180;
  (m)(0, 0) = (m)(3, 3) = 1;
  (m)(1, 1) = (m)(2, 2) = std::cos(degree);
  (m)(1, 2) = (m)(2, 1) = std::sin(degree);
  (m)(1, 2) *= -1;
  return m;
}

// Функция генерации матрицы вращения вокруг оси Y
Matrix4 Factory::makeRotationY(double degree) {
  Matrix4 m = makeEssential();
  if (fabs(degree) < m.getMatrix().getEps()) return m;
  degree *= M_PI / 180;
  (m)(1, 1) = (m)(3, 3) = 1;
  (m)(0, 0) = (m)(2, 2) = std::cos(degree);
  (m)(0, 2) = (m)(2, 0) = std::sin(degree);
  (m)(2, 0) *= -1;
  return m;
}

// Функция генерации матрицы вращения вокруг оси Z
Matrix4 Factory::makeRotationZ(double degree) {
  Matrix4 m = makeEssential();
  if (fabs(degree) < m.getMatrix().getEps()) return m;
  degree *= M_PI / 180;
  (m)(2, 2) = (m)(3, 3) = 1;
  (m)(0, 0) = (m)(1, 1) = std::cos(degree);
  (m)(1, 0) = (m)(0, 1) = std::sin(degree);
  (m)(0, 1) *= -1;
  return m;
}
}  // namespace s21