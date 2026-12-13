#include "Tortoise.h"
#include "../core/World.h"
#include <string_view>

namespace vw::animals {

  Tortoise::Tortoise(core::World &world, const core::Position &position)
      : Animal(world, position, 4, 4) {
  }

  core::SpeciesId Tortoise::speciesId() const {
    return core::SpeciesId::Tortoise;
  }

  char Tortoise::symbol() const {
    return 'T';
  }

  std::string_view Tortoise::name() const {
    return "Turtoise";
  }

  std::unique_ptr<core::Organism> Tortoise::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Tortoise>(world(), position);
  }

  bool Tortoise::wantsToMove() const {
    return world().chance(25);
  }

  bool Tortoise::deflectsAttack(const core::Organism &attacker) const {
    return attacker.strength() < 5;
  }

}
