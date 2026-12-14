#include "Hogweed.h"

#include "core/Animal.h"
#include "core/World.h"

namespace vw::plants {

  Hogweed::Hogweed(core::World &world, const core::Position &position)
      : Plant(world, position, 10) {
  }

  void Hogweed::action() {
    for (const core::Position &spot : world().neighbours(position(), 1)) {
      core::Organism *neighbour = world().organismAt(spot);
      if (neighbour == nullptr || neighbour->isImmuneToHogweed()) continue;
      if (dynamic_cast<core::Animal *>(neighbour) == nullptr) continue;
      world().log() << name() << " killed " << neighbour->name();
      neighbour->kill();
    }
    Plant::action();
  }

  void Hogweed::onEaten(core::Organism &eater) {
    if (eater.isImmuneToHogweed()) return;
    world().log() << eater.name() << " died eating " << name();
    eater.kill();
  }

  core::SpeciesId Hogweed::speciesId() const {
    return core::SpeciesId::Hogweed;
  }

  char Hogweed::symbol() const {
    return 'h';
  }

  std::string_view Hogweed::name() const {
    return "Hogweed";
  }

  std::unique_ptr<core::Organism> Hogweed::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Hogweed>(world(), position);
  }

}
