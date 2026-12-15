#include "Guarana.h"

#include "core/World.h"

namespace vw::plants {

  Guarana::Guarana(core::World &world, const core::Position &position)
      : Plant(world, position, 0) {
  }

  core::SpeciesId Guarana::speciesId() const {
    return core::SpeciesId::Guarana;
  }

  char Guarana::symbol() const {
    return 'G';
  }

  std::string_view Guarana::name() const {
    return "Guarana";
  }

  std::unique_ptr<core::Organism> Guarana::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Guarana>(world(), position);
  }

  int Guarana::sowAttempts() const {
    return 3;
  }

  void Guarana::onEaten(core::Organism &eater) {
    world().log() << "Strength of " << eater.name()
                  << " has been increaded by 3 by eating" << name();
    eater.addStrength(3);
  }

}
