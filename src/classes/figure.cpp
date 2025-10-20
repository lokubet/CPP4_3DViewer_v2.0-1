#include "figure.h"

namespace s21 {
// Реализация функции преобразования набору вершин с использованием матрицы
// аффинного преобразования
void Figure::Transform(const TransformMatrix &affine,
                       const CenterCoordinates &basis) {
  // извлечение матрицы преобразования из аффинного объекта
  const Matrix4 m_aff = affine.getOperations();
  // итераторы для входных вершин
  auto it = _vertices_input.cbegin(), it_end = _vertices_input.cend();
  // извлечение центра координат из базового объекта
  const Vector scene_center = basis._my_center_out;
  // цикл преобразования перебором каждой входной вершины
  for (double *it_out = *_vertices_output.get(),
              *it_out_end = it_out + 3 * _vertices_input.size() + 1;
       it != it_end && it_out != it_out_end; ++it) {
    Vector tmp = Factory::makeVectorTransformed(m_aff, *it);
    // преобразованная вершина сохраняется в tmp, а ее компоненты x, y и z
    // записываются в выходной массив, на который указывает it_out
    *it_out++ = tmp(0, 0);
    *it_out++ = tmp(1, 0);
    *it_out++ = tmp(2, 0);
  }
}
}  // namespace s21