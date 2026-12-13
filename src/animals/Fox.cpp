#include "Fox.h"
#include "../core/World.h"

namespace vw::animals {

  Fox::Fox(core::World &world, const core::Position &position)
      : Animal(world, position, 4, 4) {
  }

  core::SpeciesId Fox::speciesId() const {
    return core::SpeciesId::Fox;
  }

  char Fox::symbol() const {
    return 'F';
  }

  std::string_view Fox::name() const {
    return "Fox";
  }

  std::unique_ptr<core::Organism> Fox::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Fox>(world(), position);
  }

  bool Fox::isAcceptableMove(const core::Position &target) const {
    const core::Organism *occupant = world().organismAt(target);
    return occupant == nullptr || occupant->strength() <= strength();
  }

}
