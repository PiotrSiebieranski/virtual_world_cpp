#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#endif

#include "KeyboardInput.h"

namespace vw::io {

#ifdef _WIN32

  KeyboardInput::KeyboardInput() = default;
  KeyboardInput::~KeyboardInput() = default;

  Key KeyboardInput::read() const {
    const int first = _getch();

    if (first == 0 || first == 224) {
      switch (_getch()) {
        case 72: return Key::Up;
        case 80: return Key::Down;
        case 75: return Key::Left;
        case 77: return Key::Right;
        default: return Key::Other;
      }
    }

    if (first == 'e' || first == 'E') return Key::Ability;
    if (first == 'q' || first == 'Q') return Key::Quit;
    return Key::Other;
  }

#else

  KeyboardInput::KeyboardInput() {
    tcgetattr(STDIN_FILENO, &original_);
    termios raw = original_;
    raw.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
  }

  KeyboardInput::~KeyboardInput() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_);
  }

  Key KeyboardInput::read() const {
    char c = 0;
    if (::read(STDIN_FILENO, &c, 1) != 1) { return Key::Quit; }
    if (c == '\033') {
      char seq[2] = { 0, 0 };
      if (::read(STDIN_FILENO, &seq[0], 1) != 1 ||
          ::read(STDIN_FILENO, &seq[1], 1) != 1) {
        return Key::Other;
      }
      if (seq[0] == '[') {
        switch (seq[1]) {
          case 'A': return Key::Up;
          case 'B': return Key::Down;
          case 'D': return Key::Left;
          case 'C': return Key::Right;
          default: return Key::Other;
        }
      }
      return Key::Other;
    }
    if (c == 'e' || c == 'E') return Key::Ability;
    if (c == 'q' || c == 'Q') return Key::Quit;
    return Key::Other;
  }

#endif

}
