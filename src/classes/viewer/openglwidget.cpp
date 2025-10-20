#include "openglwidget.h"

openGLWidget::openGLWidget(Controller3D *controller, bool *controller_init,
                           PrintRule *rules, QWidget *parent)
    : QOpenGLWidget(parent),
      _my_controller(controller),
      is_controller_init(controller_init),
      _rules(rules) {
  resize(_widget_width, _widget_height);
}

void openGLWidget::initializeGL() {
  initializeOpenGLFunctions();
  glEnable(GL_DEPTH_TEST);
  QColor bkg_color = _rules->getBackgroundColor();
  glClearColor(bkg_color.redF(), bkg_color.greenF(), bkg_color.blueF(),
               bkg_color.alphaF());
}

void openGLWidget::resizeGL(int w, int h) { glViewport(0, 0, w, h); }

void openGLWidget::paintGL() {
  QColor bkg_color = _rules->getBackgroundColor();
  glClearColor(bkg_color.redF(), bkg_color.greenF(), bkg_color.blueF(),
               bkg_color.alphaF());
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  if (_rules->isProjectionParallel()) {
    glOrtho(-1.5, 1.5, -1.5, 1.5, -2, 1000);
  } else {
    glFrustum(-1, 1, -1, 1, 1, 99999);
    glTranslatef(0, 0, -2.8);
  }

  _my_controller->update();

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  drawFigure();
}

void openGLWidget::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton)
    _is_left_button = true;
  else if (event->button() == Qt::RightButton)
    _is_right_button = true;
  _x_mouse = event->x();
  _y_mouse = event->y();
}

void openGLWidget::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    _is_left_button = false;

  } else if (event->button() == Qt::RightButton) {
    _is_right_button = false;
  }
}

void openGLWidget::mouseMoveEvent(QMouseEvent *event) {
  if (!(*is_controller_init)) return;
  *is_controller_init = false;
  if (_is_left_button)
    _my_controller->rotateScene((_y_mouse - event->y()),
                                -(_x_mouse - event->x()), 0);
  else if (_is_right_button)
    _my_controller->moveScene((_x_mouse - event->x()) / 250.,
                              (_y_mouse - event->y()) / 250.);
  *is_controller_init = true;
  if (_is_left_button || _is_right_button) {
    _x_mouse = event->x();
    _y_mouse = event->y();
  }
  update();
}

void openGLWidget::wheelEvent(QWheelEvent *event) {
  if (event->angleDelta().y() > 0)
    _my_controller->zoomScene(1.001);
  else
    _my_controller->zoomScene(-1.001);
  update();
}

void openGLWidget::drawFigure() {
  if (!_my_controller->getScene() ||
      !_my_controller->getScene()->getFigures().size())
    return;

  if (!_rules->areVerticesHidden()) drawVertices();

  const Figure &fig = _my_controller->getScene()->getFigures()[0];

  QColor edges_color = _rules->getEdgesColor();
  glColor4d(edges_color.redF(), edges_color.greenF(), edges_color.blueF(),
            edges_color.alphaF());
  glLineWidth(_rules->getEdgesThickness());
  if (_rules->getEdgesStyle() == Qt::DashLine) {
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x1010);
  }

  for (int i = 0; i < fig.getFigureInfo().second; ++i) {
    const std::vector<int> &vertices_in_plane = fig.getEdges()[i];
    glBegin(GL_LINE_LOOP);
    for (size_t j = 0; j < vertices_in_plane.size(); ++j) {
      glVertex3d(fig.getVertices()[(vertices_in_plane[j] - 1) * 3],
                 fig.getVertices()[(vertices_in_plane[j] - 1) * 3 + 1],
                 fig.getVertices()[(vertices_in_plane[j] - 1) * 3 + 2]);
    }
    glEnd();
  }
  if (_rules->getEdgesStyle() == Qt::DashLine) {
    glDisable(GL_LINE_STIPPLE);
  }
}

void openGLWidget::drawVertices() {
  if (_rules->getVerticesStyle() == Qt::RoundCap) glEnable(GL_POINT_SMOOTH);
  glEnableClientState(GL_VERTEX_ARRAY);
  glPointSize(_rules->getVerticesSize());
  QColor vert_color = _rules->getVerticesColor();
  glColor4d(vert_color.redF(), vert_color.greenF(), vert_color.blueF(),
            vert_color.alphaF());

  const Figure &fig = _my_controller->getScene()->getFigures()[0];

  glVertexPointer(3, GL_DOUBLE, 0, fig.getVertices());
  glDrawArrays(GL_POINTS, 0, fig.getVerticesCount());
  glDisableClientState(GL_VERTEX_ARRAY);

  if (_rules->getVerticesStyle() == Qt::RoundCap) glDisable(GL_POINT_SMOOTH);
}

void openGLWidget::createGif(const QString &filename) {
  if (!gif_in_process) {
    gif_file = filename;
    gif = new QGifImage();
    timer = new QTimer();

    connect(timer, &QTimer::timeout, this, &openGLWidget::addImageToGif);
    timer->start(100);

    gif_in_process = true;
  }
}

void openGLWidget::addImageToGif() {
  ++pictures_counter;
  QPixmap map = grab(frameGeometry());
  QImage img = map.toImage();
  gif->setDefaultDelay(10);
  gif->addFrame(img);

  if (pictures_counter == 50) {
    pictures_counter = 0;
    timer->stop();
    gif->save(gif_file);
    gif_in_process = false;
    delete gif;
    delete timer;
  }
}