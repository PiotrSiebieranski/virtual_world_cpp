#include <iostream>
#include <memory>
#include <string>

#include "animals/Antelope.h"
#include "animals/CyberSheep.h"
#include "animals/Fox.h"
#include "animals/Sheep.h"
#include "animals/Tortoise.h"
#include "animals/Wolf.h"

#include "plants/Dandelion.h"
#include "plants/Grass.h"
#include "plants/Guarana.h"
#include "plants/Hogweed.h"
#include "plants/Nightshade.h"

#include "core/World.h"
#include "io/ConsoleRenderer.h"

namespace {

  constexpr int kWidth = 20;
  constexpr int kHeight = 20;
  constexpr int kCountPerSpecies = 3;

  template <typename Species> void populate(vw::core::World &world, int count) {
    for (int i = 0; i < count; ++i) {
      const auto position = world.randomFreePosition();
      if (!position) return;
      world.addOrganism(std::make_unique<Species>(world, *position));
    }
  }

}

int main() {
  using namespace vw;

  core::World world(kWidth, kHeight);
  io::ConsoleRenderer renderer("Piotr Siebierański, 210895");

  populate<animals::Wolf>(world, kCountPerSpecies);
  populate<animals::Sheep>(world, kCountPerSpecies);
  populate<animals::Fox>(world, kCountPerSpecies);
  populate<animals::Tortoise>(world, kCountPerSpecies);
  populate<animals::Antelope>(world, kCountPerSpecies);
  populate<animals::CyberSheep>(world, 2);
  populate<plants::Grass>(world, kCountPerSpecies * 2);
  populate<plants::Dandelion>(world, 3);
  populate<plants::Guarana>(world, 3);
  populate<plants::Nightshade>(world, 3);
  populate<plants::Hogweed>(world, 3);

  renderer.render(world);

  std::string input;
  while (std::getline(std::cin, input) && input != "q") {
    world.executeTurn();
    renderer.render(world);
  }
  return 0;
}
