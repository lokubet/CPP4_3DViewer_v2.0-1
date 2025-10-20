#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "facade.h"

namespace s21 {

/**
 * @brief Контроллер для управления 3D-сценой
 * Взаимодействует с объектом Facade, который инкапсулирует базовую модель и
 * обрабатвает фактическую визуализацию и манипуляцию 3D-фигурами
 */

class Controller3D {
 public:
  Controller3D() {}

  // попытка загрузить 3D-фигуру из файла и разместить в ее начальных
  // координатах
  bool loadFigure(std::string new_file, int x, int y) {
    return _my_model.loadFigure(new_file, x, y);
  }

  // возвращаем указатель на текущую сцену
  const Scene *getScene() const { return _my_model.getScene(); }

  // перемещение сцены на указанное смещение. Возможно 2D перемещение
  void moveScene(double dx, double dy, double dz = 0) {
    _my_model.moveScene(dx, dy, dz);
  }

  // вращение сцены вокруг трех осей на углы
  void rotateScene(double alpha, double beta, double gamma) {
    _my_model.rotateScene(alpha, beta, gamma);
  }

  // увеличиваем или уменьшаем масштаб на указанный коэффициент
  void zoomScene(double scale) { _my_model.zoomScene(scale); }

  // обновление сцены после внесенных изменений
  void update() { _my_model.update(); }

 private:
  Facade _my_model;
};
}  // namespace s21

#endif