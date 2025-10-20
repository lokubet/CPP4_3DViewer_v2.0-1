#ifndef BASE_FILE_READER_H
#define BASE_FILE_READER_H

#include <string>

#include "scene.h"

namespace s21 {

/**
 * @brief Абстрактный базовый класс, производный класс будет содержать логику
 * для чтения сцены из файла .obj Используется для инициализации сцены и фигуры
 * на ней из .obj файла. Функция принимает путь к файлу в виде строки, ширину и
 * высоту сцены и возвращает указатель на объект Scene
 */

class BaseFileReader {
 public:
  virtual Scene *readScene(const std::string &path, int width, int heigth) = 0;
  virtual ~BaseFileReader() {}
};
}  // namespace s21

#endif