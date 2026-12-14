#include <iostream>
#include <memory>
#include <string>

#include "animals/Antelope.h"
#include "animals/CyberSheep.h"
#include "animals/Fox.h"
#include "animals/Human.h"
#include "animals/Sheep.h"
#include "animals/Tortoise.h"
#include "animals/Wolf.h"

#include "core/Direction.h"
#include "io/KeyboardInput.h"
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

  const auto humanSpot = world.randomFreePosition();
  world.addOrganism(std::make_unique<animals::Human>(world, *humanSpot));

  io::KeyboardInput keyboard;
  renderer.render(world);

  while (true) {
    const io::Key key = keyboard.read();
    if (key == io::Key::Quit) break;
    auto *human = dynamic_cast<animals::Human *>(
        world.nearestOfSpecies(core::Position(0, 0), core::SpeciesId::Human)
    );

    if (human != nullptr) {
      switch (key) {
        case io::Key::Up: human->setDirection(core::Direction::Up); break;
        case io::Key::Down: human->setDirection(core::Direction::Down); break;
        case io::Key::Left: human->setDirection(core::Direction::Left); break;
        case io::Key::Right: human->setDirection(core::Direction::Right); break;
        case io::Key::Ability: human->activateAbility(); break;
        default: break;
      }
    }
    world.executeTurn();
    renderer.render(world);
  }
  return 0;
}
