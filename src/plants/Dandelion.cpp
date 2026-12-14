#include "Dandelion.h"

namespace vw::plants {

  Dandelion::Dandelion(core::World &world, const core::Position &position)
      : Plant(world, position, 0) {
  }

  core::SpeciesId Dandelion::speciesId() const {
    return core::SpeciesId::Dandelion;
  }

  char Dandelion::symbol() const {
    return 'd';
  }

  std::string_view Dandelion::name() const {
    return "Dandelion";
  }

  std::unique_ptr<core::Organism> Dandelion::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Dandelion>(world(), position);
  }

  int Dandelion::sowAttempts() const {
    return 3;
  }

}
