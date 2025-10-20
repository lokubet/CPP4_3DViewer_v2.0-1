#include "MainWindow.h"

#include "ui_MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  setPreferences();

  gl_widget = new openGLWidget(&_my_controller, &is_controller_init, &_rules,
                               ui->openGLWidget);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_pushButton_z_move_plus_clicked() {
  _my_controller.moveScene(0, 0, -0.05);
  gl_widget->update();
}

void MainWindow::on_pushButton_z_move_minus_clicked() {
  _my_controller.moveScene(0, 0, +0.05);
  gl_widget->update();
}

void MainWindow::on_pushButton_rigth_move_plus_clicked() {
  _my_controller.moveScene(-0.05, 0, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_rigth_move_minus_clicked() {
  _my_controller.moveScene(0.05, 0, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_left_move_plus_clicked() {
  _my_controller.moveScene(0, +0.05, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_left_move_minus_clicked() {
  _my_controller.moveScene(0, -0.05, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_X_rotate_plus_clicked() {
  _my_controller.rotateScene(0.5, 0, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_X_rotate_minus_clicked() {
  _my_controller.rotateScene(-0.5, 0, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_Y_rotate_plus_clicked() {
  _my_controller.rotateScene(0, 0.5, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_Y_rotate_minus_clicked() {
  _my_controller.rotateScene(0, -0.5, 0);
  gl_widget->update();
}

void MainWindow::on_pushButton_Z_rotate_plus_clicked() {
  _my_controller.rotateScene(0, 0, 0.5);
  gl_widget->update();
}

void MainWindow::on_pushButton_Z_rotate_minus_clicked() {
  _my_controller.rotateScene(0, 0, -0.5);
  gl_widget->update();
}

void MainWindow::on_pushButton_openFile_clicked() {
  is_controller_init = false;
  QString filename = QFileDialog::getOpenFileName(
      this, "Open an .obj file", "../../../../../examples/", "(*.obj)");
  if (_my_controller.loadFigure(filename.toStdString(), _width_painter,
                                _height_painter)) {
    is_controller_init = true;
    setModelInfo(filename);
  }
}

void MainWindow::on_pushButton_wheelPlus_clicked() {
  _my_controller.zoomScene(1.1);
  gl_widget->update();
}

void MainWindow::on_pushButton_wheelMinus_clicked() {
  _my_controller.zoomScene(-1.1);
  gl_widget->update();
}

void MainWindow::on_pushButton_chooseEdgesColor_clicked() {
  QColor color = QColorDialog::getColor(Qt::white);
  if (color.isValid()) {
    _rules.setEdgesColor(color);
  }
}

void MainWindow::on_pushButton_chooseVerticesColor_clicked() {
  QColor color = QColorDialog::getColor(Qt::white);
  if (color.isValid()) {
    _rules.setVerticesColor(color);
  }
  gl_widget->update();
}

void MainWindow::on_pushButton_chooseBackground_clicked() {
  QColor color = QColorDialog::getColor(Qt::white);
  if (color.isValid()) {
    _rules.setBackgroundColor(color);
  }
  gl_widget->update();
}

void MainWindow::on_spinBox_verticesSize_valueChanged(int arg1) {
  _rules.setVerticesSize(arg1);
  if (gl_widget) gl_widget->update();
}

void MainWindow::on_spinBox_edgeThickness_valueChanged(int arg1) {
  _rules.setEdgesThickness(arg1);
  if (gl_widget) gl_widget->update();
}

void MainWindow::on_radioButton_solidEdges_clicked(bool checked) {
  if (checked) _rules.changeEdgesStyle(Qt::SolidLine);
  gl_widget->update();
}

void MainWindow::on_radioButton_dashedEdges_clicked(bool checked) {
  if (checked) _rules.changeEdgesStyle(Qt::DashLine);
  gl_widget->update();
}

void MainWindow::on_radioButton_CircleVertices_clicked(bool checked) {
  if (checked) _rules.changeVerticesStyle(Qt::RoundCap);
  gl_widget->update();
}

void MainWindow::on_radioButton_SquareVertices_clicked(bool checked) {
  if (checked) _rules.changeVerticesStyle(Qt::SquareCap);
  gl_widget->update();
}

void MainWindow::on_radioButton_noneVertices_clicked(bool checked) {
  if (checked) _rules.hideVertices();
  gl_widget->update();
}

void MainWindow::setPreferences() {
  ui->spinBox_edgeThickness->setValue(_rules.getEdgesThickness());
  if (_rules.getEdgesStyle() == Qt::SolidLine)
    ui->radioButton_solidEdges->setChecked(true);
  else
    ui->radioButton_dashedEdges->setChecked(true);

  ui->spinBox_verticesSize->setValue(_rules.getVerticesSize());
  if (_rules.getVerticesStyle() == Qt::SquareCap && !_rules.areVerticesHidden())
    ui->radioButton_SquareVertices->setChecked(true);
  else if (!_rules.areVerticesHidden())
    ui->radioButton_CircleVertices->setChecked(true);
  else
    ui->radioButton_noneVertices->setChecked(true);

  if (_rules.isProjectionParallel())
    ui->radioButton_parallel->setChecked(true);
  else
    ui->radioButton_central->setChecked(true);
}

void MainWindow::setModelInfo(QString filename) {
  _vertices_count =
      _my_controller.getScene()->getFigures()[0].getFigureInfo().first;
  _planes_count =
      _my_controller.getScene()->getFigures()[0].getFigureInfo().second;
  ui->label_countOfVertices->setText(QString::number(_vertices_count));
  ui->label_countOfPlanes->setText(QString::number(_planes_count));
  ui->label_filename_filename->setText(filename.split('/').last());
}

void MainWindow::savePicture(const QString &extention) {
  QPixmap pic = grab(ui->widget->frameGeometry());
  QFileDialog dialog(this, tr("Select location"), ".");
  dialog.setAcceptMode(QFileDialog::AcceptSave);
  dialog.setDefaultSuffix(extention);

  QStringList filenames;

  if (!dialog.exec()) return;
  filenames = dialog.selectedFiles();
  QString filename = filenames.first();

  pic.save(filename);
}

void MainWindow::on_pushButton_bmp_clicked() { savePicture(".bmp"); }

void MainWindow::on_pushButton_jpeg_clicked() { savePicture(".jpeg"); }

void MainWindow::on_pushButton_screencast_clicked() {
  if (gl_widget->can_record_gif()) {
    QFileDialog dialog(this, tr("Select location"), ".");
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setDefaultSuffix(".gif");

    QStringList filenames;

    if (!dialog.exec()) return;
    filenames = dialog.selectedFiles();
    QString filename = filenames.first();

    gl_widget->createGif(filename);
  } else
    QMessageBox::warning(this, "Warning",
                         "Please wait for the previous GIF to be generated");
}

void MainWindow::on_radioButton_parallel_clicked(bool checked) {
  if (checked) _rules.setProjectionParallel();
  gl_widget->update();
}

void MainWindow::on_radioButton_central_clicked(bool checked) {
  if (checked) _rules.setProjectionCentral();
  gl_widget->update();
}