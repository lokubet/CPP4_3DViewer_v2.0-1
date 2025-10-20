#ifndef TRANSFORM_MATRIX_H
#define TRANSFORM_MATRIX_H

#include <memory>

#include "../matrix/matrix.h"
#include "factory.h"

namespace s21 {
/**
 * @brief Объект, который хранит отдельно матрицы поворота, вращения,
 * масштабирования, матрицу вида и пермпективы. По вызову функции
 * TransformMatrix::getOperations() возвращает **одну** матрицу для
 * переменожения вершин.
 *
 */

class TransformMatrix {
 public:
  friend class Facade;
  TransformMatrix() {}

  // конструктор копирования
  TransformMatrix(const TransformMatrix &other) {
    _scale = other._scale;
    _translation_matrix = other._translation_matrix;
    _rotation_matrix = other._rotation_matrix;
    _scale_matrix = other._scale_matrix;
  }

  // конструктор перемещения
  TransformMatrix(TransformMatrix &&other)
      : _scale(other._scale),
        _translation_matrix(other._translation_matrix),
        _rotation_matrix(other._rotation_matrix),
        _scale_matrix(other._scale_matrix),
        _view_matrix(other._view_matrix),
        _perspective_matrix(other._perspective_matrix) {}

  // перегрузочный оператор присваивания копирования
  TransformMatrix &operator=(TransformMatrix other) {
    std::swap(_scale, other._scale);
    swap(_translation_matrix, other._translation_matrix);
    swap(_rotation_matrix, other._rotation_matrix);
    swap(_scale_matrix, other._scale_matrix);
    swap(_view_matrix, other._view_matrix);
    swap(_perspective_matrix, other._perspective_matrix);
    return *this;
  }

  /**
   * @brief Перегрузка оператора для * позволяет умножать два объекта
   * TransformMatrix, объединяя их преобразования в новый TransformMatrix
   */

  TransformMatrix operator*(const TransformMatrix &other) const {
    TransformMatrix ret_matrix;
    ret_matrix._translation_matrix =
        ((other._translation_matrix) * (this->_translation_matrix));
    ret_matrix._rotation_matrix =
        ((other._rotation_matrix) * (this->_rotation_matrix));

    ret_matrix._view_matrix = ((other._view_matrix) * (this->_view_matrix));
    ret_matrix._perspective_matrix =
        ((other._perspective_matrix) * (this->_perspective_matrix));

    ret_matrix.changeScale(other._scale + this->_scale);

    return ret_matrix;
  }

  /**
   * @brief Включение в данный объект преобразований из объекта other.
   * оператор *= используется для применения преобразования (представленного
   * другим объектом TransformMatrix) к текущей матрице преобразования.
   * @param other Объект, чьи преобразования нужно включить.
   * @return TransformMatrix
   */

  TransformMatrix operator*=(const TransformMatrix &other) {
    _translation_matrix *= (other._translation_matrix);
    _rotation_matrix *= (other._rotation_matrix);

    _view_matrix *= (other._view_matrix);
    _perspective_matrix *= (other._perspective_matrix);

    if (std::fabs(std::fabs(other._scale) - 1) < 1e-6) return *this;
    if (std::fabs(other._scale) > 1e-6) changeScale(other._scale);

    return *this;
  }

  /**
   * @brief Задаем матрицу для перемещения на указанные параметры
   * @param dx Перемещение по оси х.
   * @param dy Перемещение по оси y.
   * @param dz Перемещение по оси z.
   */
  void makeTranslation(double dx, double dy, double dz = 0);

  /**
   * @brief Задаем матрицу для вращения на указанные величины углов
   * @param alpha Величина угла вращения в плоскости yz.
   * @param beta Величина угла вращения в плоскости хz.
   * @param gamma Величина угла вращения в плоскости хy.
   */
  void makeRotation(double alpha, double beta, double gamma);

  // функция возвращает объект Matrix4, представляющий некоторые преобразования
  // без изменения состояния объекта
  Matrix4 getOperations() const;

  /**
   * @brief Функция изменения масштаба на указанную величину. Масштаб не может
   * стать меньше или равным 0
   * @param scale Величина изменения масштаба.
   */
  void changeScale(double scale);

  /**
   * @brief Определяем матрицу вида с заданными параметрами
   * @param eye Положение смотрящего.
   * @param target Положение точки, на которую смотрим.
   * @param up Положение вертикальной оси. Обычно она расположена в вверх
   * экрана, т.е. это ось -у.
   * @return TransformMatrix
   */
  TransformMatrix getLookAt(const Vector &eye, const Vector &target,
                            const Vector &up);
  /**
   * @brief Определяем матрицу перспективы с заданными параметрами
   * @param fovy Угол обзора.
   * @param aspect Соотношение сторон холста (canvas).
   * @param n Относительное положение наиболее ближнего объекта для отрисовки.
   * @param f Относительное положение наиболее дальнего объекта для отрисовки.
   * @return TransformMatrix
   */
  TransformMatrix getPerspectiveView(double fovy, double aspect, double n,
                                     double f) const;
  /**
   * @brief Определяет матрицу перспективы как единичную (перспектива
   * отсутствует)
   */
  void unablePerspectiveView() const;

  /**
   * @brief Получение клона объекта
   * @return TransformMatrix
   */
  TransformMatrix getClone() const;

  /**
   * @brief Получение матрицы перспективы для рендеринга
   * @return const Matrix4&
   */
  const Matrix4 &getPerspectiveMatrix() const { return _perspective_matrix; }

  // Функция является перегрузкой оператора << для выходных потоков (например,
  // std::cout) Перегружая определяем, как объекты класса TransformMatrix должны
  // быть представлены в виде строк при их отправке в выходной поток
  friend inline std::ostream &operator<<(std::ostream &to,
                                         const TransformMatrix &from);

 private:
  mutable double _scale = 1;

  Matrix4 _translation_matrix = Factory::makeTranslation(0, 0);
  Matrix4 _rotation_matrix = Factory::makeEssential();
  mutable Matrix4 _scale_matrix = Factory::makeScale(_scale, _scale, _scale);

  Matrix4 _view_matrix = Factory::makeEssential();
  mutable Matrix4 _perspective_matrix = Factory::makeEssential();

  /**
   * @brief Задаем матрицу _scale_matrix на базе числа из _scale
   * Обновляем матрицу масштабирования на основе текущего коэффициента
   * масштабирования
   */
  void setScale() const;
};

/**
 * @brief Перегрузка оператора вывода в поток ostream.
 * @param to Стандартный поток вывода.
 * @param from Объект для принтовки.
 * @return std::ostream&
 */
inline std::ostream &operator<<(std::ostream &to, const TransformMatrix &from) {
  to << "TRANSLATION MATRIX:\n"
     << (from._translation_matrix) << "ROTATION MATRIX:\n"
     << (from._rotation_matrix) << "SCALE MATRIX:\n"
     << (from._scale_matrix) << std::endl
     << "VIEW MATRIX:\n"
     << (from._view_matrix) << std::endl
     << "PERSPECTIVE MATRIX:\n"
     << (from._perspective_matrix) << std::endl;
  return to;
}
}  // namespace s21

#endif