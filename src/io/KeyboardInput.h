#pragma once

#ifndef _WIN32
#include <termios.h>
#endif

namespace vw::io {

  enum class Key {
    Up,
    Down,
    Left,
    Right,
    Ability,
    Quit,
    Other,
  };

  class KeyboardInput {
  public:
    KeyboardInput();
    ~KeyboardInput();
    KeyboardInput(const KeyboardInput &) = delete;
    KeyboardInput &operator=(const KeyboardInput &) = delete;

    Key read() const;

  private:
#ifndef _WIN32
    termios original_;
#endif
  };

}
