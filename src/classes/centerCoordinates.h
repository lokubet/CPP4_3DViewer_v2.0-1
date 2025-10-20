#ifndef CENTER_COORDINATES_H
#define CENTER_COORDINATES_H

#include <vector>

#include "factory.h"

namespace s21 {

/**
 * @brief Гибкий конструктор для различных положений центра фигуры из различных
 * obj файлов Структура инициализирует центральную точку и оси в трехмерном
 * пространстве
 */

struct CenterCoordinates {
  explicit CenterCoordinates(int x, int y)
      : _my_center_init(Factory::makeVector(x, y, 0)),
        _my_center_out(Factory::makeVector(x, y, 0)) {
    _my_axis_init.push_back(Factory::makeVector(100 + x, 0 + y, 0));
    _my_axis_init.push_back(Factory::makeVector(0 + x, 100 + y, 0));
    _my_axis_init.push_back(Factory::makeVector(0 + x, 0 + y, 100));

    _my_axis_out.push_back(Factory::makeVector(100 + x, 0 + y, 0));
    _my_axis_out.push_back(Factory::makeVector(0 + x, 100 + y, 0));
    _my_axis_out.push_back(Factory::makeVector(0 + x, 0 + y, 100));
  }

  Vector _my_center_init = Factory::makeVector(0, 0, 0);

  Vector _my_center_out = Factory::makeVector(0, 0, 0);

  std::vector<Vector> _my_axis_init;
  std::vector<Vector> _my_axis_out;
};
}  // namespace s21

#endif