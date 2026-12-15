#include <string_view>

#include "Wolf.h"

namespace vw::animals {

  Wolf::Wolf(core::World &world, const core::Position &position)
      : Animal(world, position, 9, 5) {
  }

  core::SpeciesId Wolf::speciesId() const {
    return core::SpeciesId::Wolf;
  }

  char Wolf::symbol() const {
    return 'W';
  }

  std::string_view Wolf::name() const {
    return "Wolf";
  }

  std::unique_ptr<core::Organism> Wolf::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Wolf>(world(), position);
  }

}
