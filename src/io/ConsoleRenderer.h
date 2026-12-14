#pragma once

#include <string>

namespace vw::core {
  class World;
}

namespace vw::io {

  class ConsoleRenderer {
  public:
    explicit ConsoleRenderer(std::string authorInfo);

    void render(const core::World &world) const;

  private:
    void clearScreen() const;
    void drawHeader() const;
    void drawBoard(const core::World &world) const;
    void drawMessages(const core::World &world) const;

    std::string authorInfo_;
  };

}
