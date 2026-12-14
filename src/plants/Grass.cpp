#include "Grass.h"

namespace vw::plants {

  Grass::Grass(core::World &world, const core::Position &position)
      : Plant(world, position, 0) {
  }

  core::SpeciesId Grass::speciesId() const {
    return core::SpeciesId::Grass;
  }

  char Grass::symbol() const {
    return ',';
  }

  std::string_view Grass::name() const {
    return "Grass";
  }

  std::unique_ptr<core::Organism> Grass::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Grass>(world(), position);
  }

}
