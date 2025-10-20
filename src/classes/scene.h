#ifndef SCENE_H
#define SCENE_H

#include <utility>
#include <vector>

#include "figure.h"
#include "transformMatrix.h"

namespace s21 {

/**
 * @brief Класс, хранящий координаты фигуры и матрицу4 для ее отображения
 * Класс для представления сцены с определенной шириной и высотой, инициализируя
 * ее центр на основе этих размеров
 */

class Scene {
 public:
  explicit Scene(int width, int height)
      : _scene_center(width / 2, height / 2) {}
  // генерируется конструктор перемещения по умолчанию
  Scene(Scene&& scene) = default;
  // оператор присваивания копирования и обмена для безопасного назначения
  // объектов сцены
  Scene& operator=(Scene other) {
    std::swap(_is_ready, other._is_ready);
    std::swap(_is_central, other._is_central);
    std::swap(_scene_center, other._scene_center);
    std::swap(_scene_parameters, other._scene_parameters);

    return *this;
  }

  /**
   * @brief Функция для добавления фигуры в сцену.
   * Функция берет ссылку rvalue на объект Figure и добавляет ее в коллекцию с
   * именем _figures.
   * @param figure Временный объект типа Figure, который перемещается (не
   * копируется) во владение данного класса.
   */

  void addFigure(Figure&& figure) {
    _figures.push_back(std::forward<Figure>(figure));
    _is_ready = true;
  }

  /**
   * @brief Функция применяет преобразование к фигуре в сцене, используя матрицу
   * преобразования
   * @param operation Объект типа TransformMatrix, в котором хранится афинное
   * преобразование
   */

  void transformFigures(const TransformMatrix operation) {
    // перегруженный оператор *= позволяет умножать текущие _scene_parameters на
    // матрицу операции
    _scene_parameters *= operation;
  }

  /**
   * @brief Функция обновляет координаты фигур при наличии новых изменений
   * _is_ready = true означает, что процесс обновления завершен и система теперь
   * готова к дальнейшим операциям
   */

  void update() {
    _is_ready = false;
    for (auto it = _figures.begin(), it_end = _figures.end(); it != it_end;
         ++it) {
      // метод getLookAt устанавливает параметры камеры для рендеринга
      _scene_parameters.getLookAt(Vector{0, 0, 0}, Vector{0, 0, 1},
                                  Vector{0, 1, 0});
      // перемещаем, поворачиваем, масштабируем фигуру на основе текущих
      // параметров сцены и указанной центральной точки
      it->Transform(_scene_parameters, _scene_center);
    }
    _is_ready = true;
  }

  // функция получения координат центра сцены
  const CenterCoordinates& getSceneCenter() const { return _scene_center; }

  /**
   * @brief функция получения объекта фигуры
   * @return const std::vector<Figure>&
   */

  const std::vector<Figure>& getFigures() const { return _figures; }

  /**
   * @brief Возвращает готовность фигуры для отрисовки
   * @return true - все вершины фигуры были успешно изменены
   * @return false - изменение координат вершин не закончено
   */

  bool isNotReady() const { return !_is_ready; }

 private:
  bool _is_ready = false;
  mutable bool _is_central = false;
  std::vector<Figure> _figures;
  CenterCoordinates _scene_center;

  /**
   * @brief переменная для хранения данных преобразования, которые будут
   * применены к объектам в сцене
   */

  TransformMatrix _scene_parameters;

  /**
   * @brief Объект с правилом отрисовки. Нужен отдельный объект, т.к. он
   * используется в Scene::addFigure().
   *
   */

  // Функция указывает объекту с матричными преобразованиями на отрисовку
  // параллельной проекции
  void makeParallel() const {
    if (!_is_central) return;
    _is_central = false;
    _scene_parameters.unablePerspectiveView();
  }

  /**
   * @brief Функция указывает объекту с матричными преобразованиями на отрисовку
   * центральной проекции
   * @details Аргументы функции TransformMatrix::getPerspectiveView() выбраны
   * экспериментальным путем
   */
  void makeCentral() const {
    if (_is_central) return;
    _is_central = true;
    _scene_parameters.getPerspectiveView(90., 800. / 600., -1., -1000.);
  }
};
}  // namespace s21

#endif