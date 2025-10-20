#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCheckBox>
#include <QColorDialog>
#include <QFileDialog>
#include <QMainWindow>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>
#include <QWidget>

#include "../controller.h"
#include "openglwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

namespace {
using s21::PrintRule;
}

/**
 * @brief класс MainWindow является настраиваемым главным окном для приложения
 * Qt. Он наследуется от QMainWindow, использует макрос Q_OBJECT для включения
 * функциональности сигнал-слот и определяет конструктор и деструктор для
 * управления жизненным циклом окна
 * @details Функциональность:
 *  Загрузка вершин и рёбер из .obj файла
 *  Перемещение, вращение, масштабирование фигуры.
 *  Действия с фигурой через набор кнопок или через использование мышки:
 *  удержание ЛКМ и перетаскивание - перемещение фигуры
 *  удержание ПКМ и перетаскивание - вращение фигуры
 *  вращение колеса мыши - изменение масштаба
 */
class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

 private slots:
  // В этом разделе определяются слоты, которые являются специальными
  // функциями-членами, которые могут быть вызваны в ответ на сигналы

  void on_pushButton_left_move_minus_clicked();

  void on_pushButton_z_move_plus_clicked();

  void on_pushButton_z_move_minus_clicked();

  void on_pushButton_rigth_move_plus_clicked();

  void on_pushButton_rigth_move_minus_clicked();

  void on_pushButton_left_move_plus_clicked();

  void on_pushButton_X_rotate_plus_clicked();

  void on_pushButton_X_rotate_minus_clicked();

  void on_pushButton_Y_rotate_plus_clicked();

  void on_pushButton_Y_rotate_minus_clicked();

  void on_pushButton_Z_rotate_plus_clicked();

  void on_pushButton_Z_rotate_minus_clicked();

  void on_pushButton_openFile_clicked();

  void on_pushButton_wheelPlus_clicked();

  void on_pushButton_wheelMinus_clicked();

  void on_pushButton_chooseEdgesColor_clicked();

  void on_pushButton_chooseVerticesColor_clicked();

  void on_pushButton_chooseBackground_clicked();

  void on_spinBox_verticesSize_valueChanged(int arg1);

  void on_spinBox_edgeThickness_valueChanged(int arg1);

  void on_radioButton_solidEdges_clicked(bool checked);

  void on_radioButton_dashedEdges_clicked(bool checked);

  void on_radioButton_CircleVertices_clicked(bool checked);

  void on_radioButton_SquareVertices_clicked(bool checked);

  void on_radioButton_noneVertices_clicked(bool checked);

  void on_pushButton_bmp_clicked();

  void on_pushButton_jpeg_clicked();

  void on_pushButton_screencast_clicked();

  void on_radioButton_parallel_clicked(bool checked);

  void on_radioButton_central_clicked(bool checked);

 private:
  // Пространство имен Ui содержит классы, соответствующие виджетам и макетам,
  // определенным в файле .ui Файл .ui представляет собой XML-файл, описывающий
  // макет и свойства компонентов GUI
  Ui::MainWindow *ui;

  /**
   * @details Объект-структура. Хранит поля с информацией об особенностях
   * отрисовки. Например: цвет фона размер вершин и ребер наличие осей в
   * локальных координатах тип проекции - параллельная или центральная
   */
  PrintRule _rules;

  /**
   * @details
   * is_controller_init - флаг, поднимающейся после завершения загрузки фигуры в
   * модель. _is_left_button, _is_right_button - флаги, дифференцирующие нажатие
   * ЛКМ и ПКМ. _x_mouse, _y_mouse - координаты мыши в момент нажатия.
   * _width_painter, _height_painter - размер полотна QPainter.
   */
  bool is_controller_init = false;
  bool _is_left_button = false;
  bool _is_right_button = false;
  int _x_mouse;
  int _y_mouse;
  int _width_painter = 800;
  int _height_painter = 600;
  int _vertices_count = 0;
  int _planes_count = 0;

  /**
   * @details Объект контроллера
   */
  s21::Controller3D _my_controller = s21::Controller3D();

  // указатель на класс обработки рендеринга OpenGL
  openGLWidget *gl_widget = nullptr;

  void setPreferences();
  // функция загрузки данных модели из указанного файла и подготовки их для
  // рендеринга в контексте OpenGL
  void setModelInfo(QString filename);
  // функция сохранения текущего рендеринга OpenGL в виде файла изображения .png
  // или .jpg
  void savePicture(const QString &extention);
};
#endif