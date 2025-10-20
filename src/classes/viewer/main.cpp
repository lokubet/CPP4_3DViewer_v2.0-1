#include <QApplication>

#include "MainWindow.h"
#include "openglwidget.h"

int main(int argc, char *argv[]) {
  // инициализируем приложение и подготавливаем его к обработке
  QApplication a(argc, argv);
  // создаем главное окно приложения
  MainWindow w;
  // делаем окно видимым на экране
  w.show();
  // входим в цикл событий для обработки взаимодействий пользователя
  return a.exec();
}