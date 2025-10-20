#ifndef OPENGLWIDGET_H
#define OPENGLWIDGET_H

#define GL_SILENCE_DEPRECATION

#include <QMouseEvent>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>
#include <QTimer>
#include <QWheelEvent>

#include "../controller.h"
#include "qgifimage.h"

namespace {
using s21::Controller3D;
using s21::Figure;
using s21::PrintRule;
}  // namespace

class openGLWidget : public QOpenGLWidget, protected QOpenGLFunctions {
 public:
  openGLWidget(Controller3D *controller, bool *controller_init,
               PrintRule *rules, QWidget *parent = nullptr);
  ~openGLWidget() {}

  void createGif(const QString &filename);
  bool can_record_gif() { return !gif_in_process; }

 protected:
  void initializeGL() override;
  void paintGL() override;
  void resizeGL(int w, int h) override;

  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;

 private slots:
  void addImageToGif();

 private:
  void drawFigure();
  void drawVertices();

  s21::Controller3D *_my_controller;
  bool *is_controller_init;
  PrintRule *_rules;
  bool _is_left_button = false;
  bool _is_right_button = false;
  int _x_mouse;
  int _y_mouse;
  int _widget_width = 800;
  int _widget_height = 600;

  QTimer *timer;
  QGifImage *gif;
  int pictures_counter;
  bool gif_in_process = false;
  QString gif_file;
};

#endif