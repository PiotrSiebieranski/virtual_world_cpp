#include <iostream>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif // NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif // _WIN32

#include "ConsoleRenderer.h"

#include "core/Organism.h"
#include "core/Position.h"
#include "core/World.h"

namespace vw::io {

  ConsoleRenderer::ConsoleRenderer(std::string authorInfo)
      : authorInfo_(std::move(authorInfo)) {
  }

  void ConsoleRenderer::render(const core::World &world) const {
    clearScreen();
    drawHeader();
    drawBoard(world);
    drawMessages(world);
    std::cout.flush();
  }

  void ConsoleRenderer::clearScreen() const {
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(console, &info)) return;
    const DWORD cells = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
    const COORD origin = { 0, 0 };
    DWORD written = 0;
    FillConsoleOutputCharacterA(console, ' ', cells, origin, &written);
    FillConsoleOutputAttribute(
        console, info.wAttributes, cells, origin, &written
    );
    SetConsoleCursorPosition(console, origin);
#else
    std::cout << "\033[2J\033[H";
#endif // _WIN32
  }

  void ConsoleRenderer::drawHeader() const {
    std::cout << authorInfo_ << "\n\n";
  }

  void ConsoleRenderer::drawBoard(const core::World &world) const {
    for (int y = 0; y < world.height(); ++y) {
      for (int x = 0; x < world.width(); ++x) {
        const core::Organism *organism = world.organismAt(core::Position(x, y));
        std::cout << (organism != nullptr ? organism->symbol() : '.');
      }
      std::cout << '\n';
    }
    std::cout << '\n';
  }

  void ConsoleRenderer::drawMessages(const core::World &world) const {
    for (const std::string &message : world.messages()) {
      std::cout << message << '\n';
    }
  }

}
