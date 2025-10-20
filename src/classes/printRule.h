#ifndef PRINT_RULE_H
#define PRINT_RULE_H

#ifndef _TESTS_FOR_PROJECT_
// включаем директивы для предоставления цвета и пользовательских настроек
#include <QColor>
#include <QSettings>

namespace s21 {
class PrintRule {
 public:
  // в конструкторе создаем новый объект для хранения настроек приложения и
  // загружаем сохраненные настройки
  PrintRule() {
    _settings = new QSettings("S21", "3DViewer");
    loadSettings();
  }
  ~PrintRule() {
    saveSettings();
    delete _settings;
  }

  // сеттеры
  // обновление цвета ребер
  void setEdgesColor(const QColor &color) { _edges._color = color; }
  // изменение толщины ребер
  void setEdgesThickness(int new_thickness) {
    if (new_thickness >= 0 && new_thickness <= 10)
      _edges._thickness = new_thickness;
  }
  // обновление стиля краев (сплошная, пунктирная)
  void changeEdgesStyle(Qt::PenStyle style) {
    if (_edges._style != style) _edges._style = style;
  }
  // определяем стиль конечных точек линий (круг, квадрат)
  void changeVerticesStyle(Qt::PenCapStyle style) {
    if (_vertices._style != style) _vertices._style = style;
    _vertices._hidden = false;
  }
  void hideVertices() { _vertices._hidden = true; }
  void setVerticesColor(const QColor &color) { _vertices._color = color; }
  void setVerticesSize(int new_size) {
    if (new_size >= 0 && new_size <= 10) _vertices._size = new_size;
  }
  void setBackgroundColor(const QColor &color) { background_color = color; }
  // метод для указания что проекцию следует рассматривать как параллельную
  void setProjectionParallel() { _is_parallel = true; }
  // метод для указания что тип проекции следует рассматривать как центральную
  // (перспективную) проекцию, а не параллельную
  void setProjectionCentral() { _is_parallel = false; }
  void changeAxesVisibility() { _is_axis = !_is_axis; }

  // геттеры
  QColor getEdgesColor() const { return _edges._color; }
  int getEdgesThickness() const { return _edges._thickness; }
  Qt::PenStyle getEdgesStyle() const { return _edges._style; }
  Qt::PenCapStyle getVerticesStyle() const { return _vertices._style; }
  QColor getVerticesColor() const { return _vertices._color; }
  int getVerticesSize() const { return _vertices._size; }
  bool areVerticesHidden() const { return _vertices._hidden; }
  QColor getBackgroundColor() { return background_color; }
  bool isProjectionParallel() const { return _is_parallel; }
  bool areAxesVisible() const { return _is_axis; }

 private:
  struct Edges {
    Qt::PenStyle _style;
    QColor _color;
    int _thickness;
  };

  struct Vertices {
    Qt::PenCapStyle _style;
    bool _hidden;
    QColor _color;
    int _size;
  };

  void loadSettings() {
    /**
     * загрузка цвета фона
     * извлекаем значение, связанное с ключом "Bg_color" из объекта _settings.
     * Если ключ не существует, по умолчанию используется предопределенная
     * константа - черный цвет. Преобразовываем извлеченное значение в объект
     * QColor
     */
    background_color =
        _settings->value("Bg_color", QColorConstants::Black).value<QColor>();
    // загрузка стиля кромок (по умолчанию сплошная линия)
    _edges._style =
        _settings->value("Edges_style", QVariant::fromValue(Qt::SolidLine))
            .value<Qt::PenStyle>();
    _edges._color =
        _settings->value("Edges_color", QColorConstants::White).value<QColor>();
    _edges._thickness = _settings->value("Edges_thickness", 1).toInt();

    _vertices._style =
        _settings->value("Vertices_style", QVariant::fromValue(Qt::SquareCap))
            .value<Qt::PenCapStyle>();
    _vertices._hidden = _settings->value("Vertices_hidden", false).toBool();
    _vertices._color =
        _settings->value("Vertices_color", QColorConstants::Yellow)
            .value<QColor>();
    _vertices._size = _settings->value("Vertices_size", 1).toInt();

    _is_parallel = _settings->value("isProjParallel", false).toBool();
  }

  void saveSettings() {
    _settings->setValue("Bg_color", background_color);

    _settings->setValue("Edges_style", QVariant::fromValue(_edges._style));
    _settings->setValue("Edges_color", _edges._color);
    _settings->setValue("Edges_thickness", _edges._thickness);

    _settings->setValue("Vertices_style",
                        QVariant::fromValue(_vertices._style));
    _settings->setValue("Vertices_hidden", _vertices._hidden);
    _settings->setValue("Vertices_color", _vertices._color);
    _settings->setValue("Vertices_size", _vertices._size);

    _settings->setValue("isProjParallel", _is_parallel);
  }

 private:
  QColor background_color;
  Edges _edges;
  Vertices _vertices;
  QSettings *_settings;

  bool _is_parallel = false;
  bool _is_axis = true;
};
}  // namespace s21
#else
namespace s21 {
class PrintRule {
 public:
  bool _is_parallel = false;
  bool _is_axis = true;
};
}  // namespace s21
#endif

#endif