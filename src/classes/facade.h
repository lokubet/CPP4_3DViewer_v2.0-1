#ifndef FACADE_H
#define FACADE_H

#include <array>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "factory.h"
#include "fileReader.h"
#include "scene.h"

namespace s21 {

/**
 * @brief класс фасад позволяет загружать 3D фигуры из .obj файлов и проводить
 * манипуляции с ними
 */

class Facade {
 public:
  Facade() {}

  /**
   * @brief Загрузка фигуры из .obj файла в класс Scene
   * @param path Путь до файла.
   * @param width Ширина сцены.
   * @param heigth Высота сцены.
   * @return true. Загрузка успешна. В сцене есть хотя бы одна фигура.
   * @return false. Загрузка неудалась. Фигура не создана.
   */

  bool loadFigure(const std::string &path, int width, int height) {
    // Сброс текущей сцены, если она уже существует, установкой в nullptr
    if (_scene) _scene.reset();
    // Считывание новой сцены из файла
    _scene =
        std::unique_ptr<Scene>(_file_reader->readScene(path, width, height));
    // Если загрузка успешна, указываем, что сцена была загружена
    if (_scene) {
      // Установка флага изменения сцены (сцена была изменена)
      _is_changed = true;
      return true;
    } else
      return false;
  }

  /**
   * @brief Функция премещения фигуры на сцене методом аффинного преобразования
   * @param x Величина пермещения по x.
   * @param y Величина пермещения по y.
   * @param z Величина пермещения по z.
   */

  void moveScene(double x, double y, double z = 0) {
    if (!_scene) return;
    // Создаем экземпляр матрицы аффинного преобразования
    TransformMatrix affine;
    // Заполнение матрицы аффинного преобразования значениями перемещения
    affine.makeTranslation(x, y, z);
    // Применение преобразования к каждой фигуре в сцене
    _scene->transformFigures(affine);
    // Установка флага изменения сцены (сцена была изменена)
    _is_changed = true;
  }

  /**
   * @brief Функция вращения фигуры на сцене
   * @param alpha Величина угла вращения в плоскости уz.
   * @param beta Величина угла вращения в плоскости хz.
   * @param gamma Величина угла вращения в плоскости ху.
   */

  void rotateScene(double alpha, double beta, double gamma) {
    if (!_scene) return;
    TransformMatrix affine;
    affine.makeRotation(alpha, beta, gamma);
    _scene->transformFigures(affine);
    _is_changed = true;
  }

  /**
   * @brief Функция масштабирования фигуры на сцене
   * @param scale Коэффициент увеличения масштаба фигуры.
   */

  void zoomScene(double scale) {
    if (!_scene) return;
    TransformMatrix affine;
    affine.changeScale(scale);
    _scene->transformFigures(affine);
    _is_changed = true;
  }

  /**
   * @brief Получение объекта сцены
   * @return возвращает необработанный указатель на управляемый объект
   */

  const Scene *getScene() const { return _scene.get(); }

  /**
   * @brief Функция для учёта преобразований фигуры. Функцию нужно вызывать
   * перед Facade::getScene()
   */

  void update() {
    if (_is_changed) {
      _scene->update();
      _is_changed = false;
    }
  }

 private:
  // Флаг для обозначения наличия неучтённых изменений
  bool _is_changed = false;

  // _scene - объект сцены с фигурами
  // _file_reader - объект с функцией для создания фигуры и её размещения в
  // Scene

  std::unique_ptr<Scene> _scene;
  std::unique_ptr<BaseFileReader> _file_reader =
      std::unique_ptr<BaseFileReader>(new FileReader());
};
}  // namespace s21

#endif