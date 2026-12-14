#include <iostream>
#include <memory>
#include <string>

#include "animals/Antelope.h"
#include "animals/Fox.h"
#include "animals/Sheep.h"
#include "animals/Tortoise.h"
#include "animals/Wolf.h"
#include "core/World.h"
#include "io/ConsoleRenderer.h"
#include "plants/Grass.h"

namespace {

  constexpr int kWidth = 20;
  constexpr int kHeight = 20;
  constexpr int kCountPerSpecies = 3;

  template <typename Species> void populate(vw::core::World &world, int count) {
    for (int i = 0; i < count; ++i) {
      const auto position = world.randomFreePosition();
      if (!position) { return; }
      world.addOrganism(std::make_unique<Species>(world, *position));
    }
  }

}

int main() {
  using namespace vw;

  core::World world(kWidth, kHeight);
  io::ConsoleRenderer renderer("Jan Kowalski, 123456");

  populate<animals::Wolf>(world, kCountPerSpecies);
  populate<animals::Sheep>(world, kCountPerSpecies);
  populate<animals::Fox>(world, kCountPerSpecies);
  populate<animals::Tortoise>(world, kCountPerSpecies);
  populate<animals::Antelope>(world, kCountPerSpecies);
  populate<plants::Grass>(world, kCountPerSpecies * 2);

  renderer.render(world);

  std::string input;
  while (std::getline(std::cin, input) && input != "q") {
    world.executeTurn();
    renderer.render(world);
  }
  return 0;
}
