#ifndef FILE_READER_H
#define FILE_READER_H

#include <clocale>
#include <fstream>

#include "baseFileReader.h"

namespace s21 {

/**
 * @brief Класс, переопределяющий абстрактный класс BaseFileReader
 * Используется для чтения фигуры из файла .obj (считывание положения вершин и
 * ребер), создания и возврата объекта Scene
 */

class FileReader : public BaseFileReader {
 public:
  Scene *readScene(const std::string &path, int width, int height) override {
    _vertices_in_plane = 0;
    setlocale(LC_ALL, "en_US.UTF-8");
    // проверяем, что имя файла имеет расширение .obj
    if (!isCorrectName(path)) return nullptr;

    std::ifstream file(path);
    if (file.is_open()) {
      Scene *ret_scene = new Scene(width, height);
      std::string buff;
      _vertices_input.clear();
      _planes_input.clear();
      // игнорируем любые начальные пробелы в файле
      file >> std::ws;
      // считываем файл построчно, обрабатывая каждую строку функцией
      // stringProcessing
      while (getline(file, buff)) stringProcessing(buff);
      // После обработки файла, создается фигура с использованием обработанных
      // вершин и плоскостей, фигуру добавляем в сцену
      ret_scene->addFigure(Figure(std::move(_vertices_input),
                                  std::move(_planes_input),
                                  _vertices_in_plane));
      // возвращаем созданную сцену
      return ret_scene;
    } else
      return nullptr;
  }

 private:
  /**
   * @brief Проверка имени файла на наличие расширения .obj
   * @param name Путь до файла.
   * @return true - файл с расширением .obj
   * @return false - файл без расширения .obj
   */

  bool isCorrectName(std::string name) {
    std::string extention = ".obj";
    // проверка на совпадение первого и последнего вхождения .obj, наличия
    // символов после расширения .obj
    auto ind_first_dot = name.find(".obj");
    auto ind_last_extention_match = name.rfind(extention);
    if (ind_first_dot != ind_last_extention_match ||
        ind_last_extention_match + 4 < name.size())
      return false;
    return true;
  }

  /**
   * @brief Считывание double чисел из строки в координаты вершины
   * Функция принимает строку и преобразует ее в координаты трехмерного вектора,
   * добавляя этот вектор в список _vertices_input
   * @param string Строка для считывания.
   */

  void strtovert(std::string &string) {
    // массив для хранения координат
    std::array<double, 3> coordinates;
    // переменная для отслеживания начала текущей подстроки
    size_t first = 0;
    // переменная для отслеживания конца текущей подстроки
    size_t end = 2;
    // заполнение пробелами между числами для корректной работы функции
    // std:stod() при парсинге чисел
    fillSpace(string, 0, 2);
    // цикл преобразования строк в числа
    for (int i = 0; i < 3; ++i) {
      first = end;
      coordinates[i] = std::stod(string, &end);
      fillSpace(string, first, end);
    }
    // когда все три координаты получены, создается объект Factory::makeVector,
    // который добавляется в контейнер _vertices_input
    _vertices_input.push_back(
        Factory::makeVector(coordinates[0], coordinates[1], coordinates[2]));
  }

  /**
   * @brief Считывание double чисел из строки в индексы соединенных вершин
   * Строка в процессе обработки заполняется пробелами.
   * @param string Строка для считывания.
   */

  void strtopln(std::string &string) {
    // объявляем вектор целых чисел для хранения индекса вершин
    std::vector<int> vertices;
    int vert_in_plane = _vertices_in_plane;
    fillSpace(string, 0, 2);
    // циклом проходимся по каждому символу в строке, проверяем, не является ли
    // текущий символ пробелом если это не пробел, цикл пытается найти следующий
    // пробел в строке, начиная с текущего индекса i
    for (size_t i = 0, end = string.size(), diff, last_sym; i < end; ++i) {
      if (string[i] != ' ') {
        i = string.find(' ', i);
        fillSpace(string, 0, i);
        --i;
        continue;
      }

      try {
        // переменная scanned_idx будет содержать целочисленное значение,
        // полученное из строки
        int scanned_idx = 0;
        // преобразование строки в целое число.
        // &last_sym - указатель на символ, который указывает на первый символ
        // после числа в строке
        scanned_idx = std::stoi(string, &last_sym);
        vertices.push_back(scanned_idx);
        // расчет того, сколько символов было обработано в строке
        diff = last_sym - i - 1;

        fillSpace(string, i, last_sym);
        i += diff;
        // если при инициализации переменной vert_in_plane поле счетчика вершин
        // в грани было равно 0, значит вершины в грани еще не считали -
        // увеличиваем переменную, отслеживающую количество вершин в плоскости
        if (!vert_in_plane) ++_vertices_in_plane;
      } catch (const std::invalid_argument &e) {
      }
    }

    _planes_input.push_back(std::move(vertices));
  }

  /**
   * @brief Функция для заполнения строки пробелами
   * @param string Использование ссылки позволяет функции изменять исходную
   * переданную ей строку
   * @param from Начальный индекс, с которого начинается замена символов
   * пробелами
   * @param to Конечный индекс (исключая), до которого символы будут заменены
   * пробелами
   */

  void fillSpace(std::string &string, size_t from, size_t to) {
    for (size_t i = from; i < to && i < string.size(); ++i) string[i] = ' ';
  }

  /**
   * @brief Функция для определения типа инициализируемого элемента в
   * соотвествии со стандартом .obj файлов Функция проверяет начало входной
   * строки на наличие определенных префиксов ("v " или "f "). В зависимости от
   * найденного префикса вызывается одну из двух функций для соответствующей
   * обработки строки.
   * @param string
   */

  void stringProcessing(std::string &string) {
    if (string.find("v ") == 0) {
      strtovert(string);
    } else if (string.find("f ") == 0) {
      strtopln(string);
    }
  }

  std::vector<Vector> _vertices_input;
  std::vector<std::vector<int>> _planes_input;
  // переменная, показывающая сколько вершин нужно соединить, чтобы получить
  // грань
  int _vertices_in_plane = 0;
};
}  // namespace s21

#endif