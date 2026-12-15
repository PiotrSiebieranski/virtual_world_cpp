#include "Nightshade.h"

#include "core/World.h"

namespace vw::plants {

  Nightshade::Nightshade(core::World &world, const core::Position &position)
      : Plant(world, position, 99) {
  }

  core::SpeciesId Nightshade::speciesId() const {
    return core::SpeciesId::Guarana;
  }

  char Nightshade::symbol() const {
    return 'n';
  }

  std::string_view Nightshade::name() const {
    return "Nightshade";
  }

  std::unique_ptr<core::Organism> Nightshade::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Nightshade>(world(), position);
  }

  int Nightshade::sowAttempts() const {
    return 3;
  }

  void Nightshade::onEaten(core::Organism &eater) {
    world().log() << eater.name() << " died eating " << name();
    eater.kill();
  }
}
