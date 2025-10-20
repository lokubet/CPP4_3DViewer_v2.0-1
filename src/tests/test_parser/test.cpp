#include "test.h"

using namespace s21;

const int x = 800;
const int y = 600;
// количество пикселей
inline const int x_shift_test = 10;
inline const int y_shift_test = 15;
// градус угла
inline const double alpha_test = 15;
inline const double beta_test = 20;
inline const double gamma_test = 25;
// число для увеличения
inline const double scale_test = 10;

const int cube_vertices_size = 24;

/**
 * массив, представляющий вершину куба
 * Каждая вершина определяется тремя координатами (x, y, z)
 * координаты взяты из .obj файла (значения после символа v)
 * */

const double cube_vertices[cube_vertices_size] = {
    0.5, 1,  -0.5, 0.5, 1,  0.5, -0.5, 1,  0.5, -0.5, 1,  -0.5,
    1,   -1, -1,   1,   -1, 1,   -1,   -1, 1,   -1,   -1, -1};

// Значения координат тех же вершин куба, но со смещением в направлениях x и y
const double cube_vertices_shifted_plus[cube_vertices_size]{
    -9.5, 16, -0.5, -9.5, 16, 0.5, -10.5, 16, 0.5, -10.5, 16, -0.5,
    -9,   14, -1,   -9,   14, 1,   -11,   14, 1,   -11,   14, -1};

// массив содержит координаты вершин после преобразования поворота
const double cube_vertices_rotated[cube_vertices_size]{
    0.549418,  0.666796,  -0.868057, 0.958213,  0.761747,  0.0396163,
    0.106562,  1.15888,   0.381636,  -0.302233, 1.06393,   -0.526037,
    0.114865,  -1.40492,  -1.00648,  0.932455,  -1.21502,  0.808864,
    -0.770846, -0.420755, 1.4929,    -1.58844,  -0.610657, -0.322443};

// массив содержит координаты, масштабированные с определенным коэффициентом
// scale_test
const double cube_vertices_scale[cube_vertices_size]{
    0.5 * (scale_test),  1 * (scale_test),  -0.5 * (scale_test),
    0.5 * (scale_test),  1 * (scale_test),  0.5 * (scale_test),
    -0.5 * (scale_test), 1 * (scale_test),  0.5 * (scale_test),
    -0.5 * (scale_test), 1 * (scale_test),  -0.5 * (scale_test),
    1 * (scale_test),    -1 * (scale_test), -1 * (scale_test),
    1 * (scale_test),    -1 * (scale_test), 1 * (scale_test),
    -1 * (scale_test),   -1 * (scale_test), 1 * (scale_test),
    -1 * (scale_test),   -1 * (scale_test), -1 * (scale_test)};

/**
 * 2D вектор куба, представляющий его грани
 * каждый внутренний вектор содержит индексы вершин, составляющих грань куба
 */

const std::vector<std::vector<int>> cube_edges{
    std::vector<int>{1, 2, 3, 4}, std::vector<int>{3, 4, 8, 7},
    std::vector<int>{2, 3, 7, 6}, std::vector<int>{1, 2, 6, 5},
    std::vector<int>{5, 6, 7, 8}, std::vector<int>{1, 4, 8, 5}};

// функция сравнения двух массивов на равенство, сравнение выполняется в группах
// по три элемента за раз
bool equals(const double *v, const double *arr2, size_t arr1_size) {
  bool ret_val = true;

  for (size_t i = 0; i < arr1_size; i += 3) {
    // сравнение проверяет, больше ли абсолютная разница между каждым
    // соответствующим элементом небольшого порога
    if (std::fabs(v[i] - arr2[i]) > 1e-5 ||
        std::fabs(v[i + 1] - arr2[i + 1]) > 1e-5 ||
        std::fabs(v[i + 2] - arr2[i + 2]) > 1e-5) {
      ret_val = false;
    }
  }

  return ret_val;
}

// проверка метода loadFigure контроллера на правильность работы при допустимых
// и недопустимых именах файлов
TEST(FileReader, test1) {
  s21::Controller3D controller;

  EXPECT_FALSE(controller.loadFigure("wrong_file", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong.objfile", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong_file.obj", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong_file.obj.obj", x, y));
  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  EXPECT_TRUE(controller.loadFigure("models/revolver.obj", x, y));
}

// проверка функциональности 3D-контроллера, который загружает 3D-фигуру из
// файла и проверяет ее свойства
TEST(InputTest, test2) {
  Controller3D controller;
  // проверка успешности загрузки 3D-фигуры из указанного файла
  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  // проверка готовности сцены к рендерингу
  controller.update();
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());
  // извлечение фигур, извлечение вершин и ребер из первой фигуры
  auto figures = Scene->getFigures();
  const double *vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices_size));
}

// проверка корректного обновление перемещенных вершин фигуры
TEST(MoveSceneTest, test3) {
  Controller3D controller;

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.moveScene(x_shift_test, y_shift_test);

  controller.update();
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_shifted_plus, vertices, cube_vertices_size));

  // Движение в обратную сторону

  controller.moveScene(-x_shift_test, -y_shift_test);

  controller.update();
  Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  figures = Scene->getFigures();
  vertices = (figures[0]).getVertices();
  edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices_size));
}

// проверка корректного обновление вершин фигуры после ее поворота
TEST(RotateSceneTest, test4) {
  Controller3D controller;

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.rotateScene(alpha_test, beta_test, gamma_test);

  controller.update();
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_rotated, vertices, cube_vertices_size));
}

TEST(RotateSceneTest, test5) {
  Controller3D controller;

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.rotateScene(alpha_test, 0, 0);
  controller.rotateScene(-alpha_test, 0, 0);

  controller.update();
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices_size));
}

// проверка корректного обновление вершин фигуры после масштабирования
TEST(ScaleSceneTest, test6) {
  Controller3D controller;

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.zoomScene(scale_test);

  controller.update();
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_scale, vertices, cube_vertices_size));

  controller.zoomScene(0);
  controller.update();
  Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  figures = Scene->getFigures();
  vertices = (figures[0]).getVertices();
  edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_scale, vertices, cube_vertices_size));
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}