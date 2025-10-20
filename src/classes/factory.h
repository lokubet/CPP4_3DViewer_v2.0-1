#ifndef FACTORY_H
#define FACTORY_H

#include <memory>
#include <string>
#include <vector>

#include "../matrix/matrix.h"
#include "../matrix/vector.h"

namespace s21 {
using namespace my_matrix;

/**
 * @brief Factory - cлужебный класс, предоставляет статические методы для
 * создания мат объектов (векторы и матрицы) Все функции динамически
 * распределяют память, кроме Factory::makeVectorTransformed.
 */

class Factory {
 public:
  // Cоздание нового объекта Vector с заданными координатами
  static Vector makeVector(double x, double y, double z);
  // Создание матрицы, представляющей необходимое преобразование для задач
  // калибровки трехмерной реконструкции
  static Matrix4 makeEssential();
  // Функция преобразования заданного вектора с помощью матрицы преобразования
  // 4x4
  static Vector makeVectorTransformed(const Matrix4 &m, const Vector &v);
  // Создание матрицы перемещения объектов в трехмерном пространстве
  static Matrix4 makeTranslation(double dx, double dy, double dz = 0);
  // Создание матрицы масштабирования объектов в трехмерном пространстве
  static Matrix4 makeScale(double sx, double sy, double sz);
  // Создание матрицы вращения объектов в трехмерном пространстве на основе
  // углов Эйлера (альфа, бета, гамма) в радианах
  static Matrix4 makeRotation(double alfa, double beta, double gamma);
  // Создание матриц преобразования 4x4, которые представляют собой вращение
  // вокруг осей X, Y, Z в градусах
  static Matrix4 makeRotationX(double degree);
  static Matrix4 makeRotationY(double degree);
  static Matrix4 makeRotationZ(double degree);

  /**Функция генерации матрицы вида, представляющей собой преобразование из
   * мирового пространства в пространство камеры eye - положение камеры в
   * мировом пространстве. target - точка в мировом пространстве, на которую
   * смотрит камера. up - направление вверх камеры в мировом пространстве.
   */
  static Matrix4 getLookAt(const Vector &eye, const Vector &target,
                           const Vector &up);

  /**Расчет матрицы перспективного вида
   * fovy - угол поля зрения в направлении y, измеряемый в радианах. Это
   * значение определяет ширину угла обзора. aspect - значение гарантирует, что
   * перспективный вид будет правильно масштабирован для области просмотра. n -
   * определяет, насколько близко объекты могут находиться к камере, прежде чем
   * они будут отсечены. f - определяет, насколько далеко объекты могут
   * находиться от камеры, прежде чем они будут отсечены.
   */
  static Matrix4 getPerspectiveView(double fovy, double aspect, double n,
                                    double f);

  /**
   * @brief Шаблонная функция для копирования вершин из вектора в вектор
   * @tparam T предполагается использование std::vector<Vector>.
   * @param source Источник копирования - исходный вектор.
   * @param dest Вектор, в который выполняется копирование - вектор назначения.
   * @return T&
   */

  template <typename T>
  static T &makeStdVector(T &source, T &dest) {
    dest.clear();
    for (auto it = source.begin(), it_end = source.end(); it != it_end; ++it)
      dest.push_back(Vector(*it));
    return dest;
  }

  /**
   * @brief Шаблон функции для копирования вектора векторов интов
   * @param source Константная ссылка на исходный вектор векторов.
   * @param dest Ссылка на вектор векторов, в который выполняется копирование.
   * @return std::vector<std::vector<int>>& - ссылка на вектор назначения.
   */

  static std::vector<std::vector<int>> &makeStdVector(
      const std::vector<std::vector<int>> &source,
      std::vector<std::vector<int>> &dest) {
    dest.clear();
    for (auto it = source.begin(), it_end = source.end(); it != it_end; ++it) {
      dest.push_back(*it);
    }
    return dest;
  }
};
}  // namespace s21

#endif