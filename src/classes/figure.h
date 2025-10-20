#ifndef FIGURE_H
#define FIGURE_H

#include <memory>
#include <vector>

#include "centerCoordinates.h"
#include "factory.h"
#include "printRule.h"
#include "transformMatrix.h"

namespace s21 {

/**
 * @brief Класс с исходными координатами вершин фигуры, измененными вершинами
 *        и индексами соединенных ребрами вершин
 */

class Figure {
 public:
  // Конструктор копирования предназначен для создания нового экземпляра фигуры
  // как копии существующего экземпляра
  Figure(const Figure &other)
      : _vertices_input(other._vertices_input),
        _planes_input(other._planes_input),
        _vertices_output(other._vertices_output),
        _vertices_in_plane(other._vertices_in_plane),
        _center(other._center),
        _affine(other._affine),
        extreme_values(other.extreme_values) {}

  // Конструктор для инициализации объекта Figure с набором вершин и плоскостей,
  // управляющий памятью для выходных вершин
  Figure(std::vector<Vector> &&other_vert,
         std::vector<std::vector<int>> &&other_planes, int vertices_in_plane) {
    std::swap(_vertices_input, other_vert);
    std::swap(_planes_input, other_planes);
    _vertices_output =
        std::make_unique<double *>(new double[3 * _vertices_input.size()]);
    _vertices_in_plane = vertices_in_plane;
  }

  // Оператор присваивания копирования для класса Figure
  Figure &operator=(Figure other) {
    std::swap(_vertices_input, other._vertices_input);
    std::swap(_planes_input, other._planes_input);
    std::swap(_vertices_output, other._vertices_output);
    std::swap(_vertices_in_plane, other._vertices_in_plane);
    std::swap(_center, other._center);
    std::swap(_affine, other._affine);
    std::swap(extreme_values, other.extreme_values);
    return *this;
  }

  /**
   * @brief Функция возвращает указатель на вершины геометрической фигуры
   * @return const std::vector<Vector>&
   */

  const double *getVertices() const { return *_vertices_output.get(); }

  // Функция возвращает количество вершин, сохраненных в переменной-члене с
  // именем _vertices_input
  size_t getVerticesCount() const { return _vertices_input.size(); }

  /**
   * @brief Функция предназначена для представления ребер
   * @return const std::vector<std::vector<int>>
   */

  const std::vector<std::vector<int>> &getEdges() const {
    return _planes_input;
  }

  /**
   * @brief Функция получения центра координат фигуры
   * @return const CenterCoordinates&
   */

  const CenterCoordinates &getCenterCoordinates() const { return _center; }

  /**
   * @brief Функуия для извлечения или применения исправлений на основе другой
   * матрицы преобразования
   * @param other
   */

  void getCorrections(TransformMatrix other) { _affine = other.getClone(); }

  /**
   * @brief Функция для матричных преобразований на все вершины
   * Функция каждый раз изменяет положение начальных координат и помещает их в
   * _vertices_output.
   * @param affine Функция выполняет вызов функции из TransformMatrix для
   * получения одной матрицы4.
   * @param basis Объект с центром координат для преобразований
   */

  void Transform(const TransformMatrix &affine, const CenterCoordinates &basis);

  // Функция создает std::pair, используя размеры двух контейнеров (вершины и
  // грани), и возвращает его
  std::pair<int, int> getFigureInfo() const {
    return std::pair<int, int>(_vertices_input.size(), _planes_input.size());
  }

  // Функция предназначена для получения количества вершин, лежащих в
  // определенной плоскости
  int getVerticesInPlaneCount() const { return _vertices_in_plane; }

 private:
  // вектор для хранения коллекции вершин, которые являются точками в
  // пространстве
  std::vector<Vector> _vertices_input;
  // Внутренние вектора - плоскость, где целые числа - индексы, ссылающиеся на
  // вершины в _vertices_input
  std::vector<std::vector<int>> _planes_input;
  // указатель на переменную, хранящую выходные вершины
  std::shared_ptr<double *> _vertices_output;
  // переменная для хранения количества вершин, которые существуют в
  // определенной плоскости
  int _vertices_in_plane;
  // создаем объект с инициализацией начала координат
  CenterCoordinates _center = CenterCoordinates(0, 0);
  // переменная для различных преобразований элементов фигуры
  TransformMatrix _affine;

  typedef struct extremeValues {
    int min[3] = {0, 0, 0};
    int max[3] = {0, 0, 0};
  } extremeValues;
  // переменная для хранения максимальных и минимальных значений
  extremeValues extreme_values;
};
}  // namespace s21

#endif