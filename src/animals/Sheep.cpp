#include <string_view>

#include "Sheep.h"

namespace vw::animals {

  Sheep::Sheep(core::World &world, const core::Position &position)
      : Animal(world, position, 4, 4) {
  }

  core::SpeciesId Sheep::speciesId() const {
    return core::SpeciesId::Sheep;
  }

  char Sheep::symbol() const {
    return 'S';
  }

  std::string_view Sheep::name() const {
    return "Sheep";
  }

  std::unique_ptr<core::Organism> Sheep::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Sheep>(world(), position);
  }

}
