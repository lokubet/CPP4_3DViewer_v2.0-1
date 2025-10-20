#include "tests.h"

namespace s21 {
class Dummy : public SceneDrawerBase {
  void drawScene(
      [[maybe_unused]] const Scene& /*__attribute_maybe_unused__*/ scene,
      [[maybe_unused]] const PrintRule& /*__attribute_maybe_unused__*/
          rules) {}
};
}  // namespace s21