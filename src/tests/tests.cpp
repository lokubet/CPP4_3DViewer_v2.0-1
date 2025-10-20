
#include "tests.h"

using namespace s21;

inline const int x = 800;
inline const int y = 600;
// количество пикселей
inline const int x_shift_test = 10;
inline const int y_shift_test = 15;
// градус угла
inline const double alpha_test = 15;
inline const double beta_test = 20;
inline const double gamma_test = 25;
// число для увеличения
inline const double scale_test = 10;

/**
 * объявление и инициализация постоянного вектора объектов Vector,
 * представляющих вершины куба координаты x, y и z предоставляются в качестве
 * аргументов конструктора
 */
inline const std::vector<Vector> cube_vertices{
    Vector(0.5, 1, -0.5), Vector(-0.5, 1, 0.5), Vector(0.5, 1, 0.5),
    Vector(1, 1, 1),      Vector(1, -1, 1),     Vector(-0.5, 1, -0.5),
    Vector(-1, -1, 1),    Vector(-1, -1, -1)};

/**
 * 2D вектор куба, представляющий его грани
 * каждый внутренний вектор содержит индексы вершин, составляющих грань куба
 */
inline const std::vector<std::vector<int>> cube_edges{
    std::vector<int>{1, 2, 3, 4}, std::vector<int>{3, 4, 8, 7},
    std::vector<int>{2, 3, 7, 6}, std::vector<int>{1, 2, 6, 5},
    std::vector<int>{5, 6, 7, 8}, std::vector<int>{1, 4, 8, 5}};

// вектор объектов Vector, которые представляют вершины куба, смещенного в
// трехмерном пространстве
inline const std::vector<Vector> cube_vertices_shifted_plus{
    Vector(-0.5, 1, 0.5), Vector(-0.5, 1, -0.5), Vector(0.5, 1, -0.5),
    Vector(0.5, 1, 0.5),  Vector(-1, -1, 1),     Vector(-1, -1, -1),
    Vector(1, -1, -1),    Vector(1, -1, 1)};

// вектор объектов Vector, которые представляют вершины куба, повернутого в
// трехмерном пространстве
inline const std::vector<Vector> cube_vertices_rotated{
    Vector(399.451, 300.667, 0.5),  Vector(399.042, 300.762, -0.5),
    Vector(399.893, 301.159, -0.5), Vector(400.302, 301.064, 0.5),
    Vector(399.885, 298.595, 1),    Vector(399.068, 298.785, -1),
    Vector(400.771, 299.579, -1),   Vector(401.588, 299.389, 1)};

// вектор объектов Vector, которые представляют вершины куба, масштабированные с
// коэффициентом scale_test
inline const std::vector<Vector> cube_vertices_scale{
    Vector(-0.5 * (scale_test), 1 * (scale_test), 0.5),
    Vector(-0.5 * (scale_test), 1 * (scale_test), -0.5),
    Vector(0.5 * (scale_test), 1 * (scale_test), -0.5),
    Vector(0.5 * (scale_test), 1 * (scale_test), 0.5),
    Vector(-1 * (scale_test), -1 * (scale_test), 1),
    Vector(-1 * (scale_test), -1 * (scale_test), -1),
    Vector(1 * (scale_test), -1 * (scale_test), -1),
    Vector(1 * (scale_test), -1 * (scale_test), 1)};

// Координаты точек предполагают предоставление углов куба, рассматриваемого с
// перспективы
inline const std::vector<Vector> cube_perspective{
    Vector(399.499, 301.002, 0.5),  Vector(399.501, 300.998, -0.5),
    Vector(400.499, 300.998, -0.5), Vector(400.501, 301.002, 0.5),
    Vector(398.997, 298.997, 1),    Vector(399.003, 299.003, -1),
    Vector(400.997, 299.003, -1),   Vector(401.003, 298.997, 1)};

// функция сравнения вектора объектов Vector с необработанным массивом чисел
// двойной точности
bool equals(const std::vector<Vector> &v, const double *arr2, size_t arr1_size,
            size_t arr2_size) {
  bool ret_val;
  // итератор инициализируется началом вектора v
  auto it = v.begin();

  /**
   * первое условие цикла выводит текущий элемент вектора и текущий элемент
   * массива второе условие проверяет, приблизительно ли равен первый элемент
   * вектора первому элементу массива третье условие выводит второй элемент
   * вектора и следующий элемент массива четвертое условие проверяет,
   * приблизительно ли равен второй элемент вектора следующему элементу массива
   * пятое условие проверяет, больше ли arr1_size и arr2_size нуля
   */
  while (
      (std::cout << "---X: " << (*it)(0, 0) << "\nX: " << *arr2 << std::endl) &&
      fabs((*it++)(0, 0) - *arr2++) < 1e-6 &&
      (std::cout << "---Y: " << (*it)(1, 0) << "\nY: " << *arr2 << std::endl) &&
      std::fabs((*it++)(1, 0) - *arr2++) < 1e-6 && arr1_size-- && arr2_size) {
    ++arr2;
    arr2_size -= 3;
  }
  ++arr1_size;
  ++arr2_size;
  // проверка, равны ли arr1 и arr2 нулю
  if (!arr1_size && !arr2_size)
    ret_val = true;
  else
    ret_val = false;

  return ret_val;
}

// проверки поведения метода загрузки фигуры в классе Controller3D
TEST(InputTest, test1) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_FALSE(controller.loadFigure("wrong_file", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong.objfile", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong_file.obj", x, y));
  EXPECT_FALSE(controller.loadFigure("wrong_file.obj.obj", x, y));
  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  EXPECT_TRUE(controller.loadFigure("models/revolver.obj", x, y));
}

// проверка, что вершины загруженной фигуры (куб) соответствуют ожидаемым
// вершинам в коллекции вершин проверка равенства ребер
TEST(InputTest, test2) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));

  controller.update(/*rules*/);
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices.size(),
                     (figures[0]).getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));
}

// Аналогичная проверка после смещений фигуры
TEST(MoveSceneTest, test3) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.moveScene(x_shift_test, y_shift_test);

  controller.update(/*rules*/);
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_shifted_plus, vertices,
                     cube_vertices_shifted_plus.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));

  // Движение в обратную сторону

  controller.moveScene(-x_shift_test, -y_shift_test);

  controller.update(/*rules*/);
  Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  figures = Scene->getFigures();
  vertices = (figures[0]).getVertices();
  edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));
}

// Аналогичная проверка после вращения фигуры
TEST(RotateSceneTest, test4) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.rotateScene(alpha_test, beta_test, gamma_test);

  controller.update(/*rules*/);
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_rotated, vertices,
                     cube_vertices_rotated.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));
}

TEST(RotateSceneTest, test5) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.rotateScene(alpha_test, 0, 0);
  controller.rotateScene(-alpha_test, 0, 0);

  controller.update(/*rules*/);
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices, vertices, cube_vertices.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));
}

// Аналогичная проверка после масштабирования фигуры
TEST(ScaleSceneTest, test6) {
  std::shared_ptr<Dummy> placeholder_drawer = std::make_shared<Dummy>();
  Controller3D controller(placeholder_drawer);

  EXPECT_TRUE(controller.loadFigure("models/cube.obj", x, y));
  controller.zoomScene(scale_test);

  controller.update(/*rules*/);
  auto Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  auto figures = Scene->getFigures();
  auto vertices = (figures[0]).getVertices();
  auto edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_scale, vertices, cube_vertices_scale.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));

  controller.zoomScene(0);
  controller.update(/*rules*/);
  Scene = controller.getScene();
  EXPECT_FALSE(Scene->isNotReady());

  figures = Scene->getFigures();
  vertices = (figures[0]).getVertices();
  edges = (figures[0]).getEdges();

  EXPECT_TRUE(equals(cube_vertices_scale, vertices, cube_vertices_scale.size(),
                     figures[0].getVerticesCount()));
  EXPECT_TRUE(std::equal(edges.begin(), edges.end(), cube_edges.begin()));
}