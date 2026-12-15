#include <string_view>

#include "core/World.h"

#include "Antelope.h"

namespace vw::animals {

  Antelope::Antelope(core::World &world, const core::Position &position)
      : Animal(world, position, 4, 4) {
  }

  core::SpeciesId Antelope::speciesId() const {
    return core::SpeciesId::Antelope;
  }

  char Antelope::symbol() const {
    return 'A';
  }

  std::string_view Antelope::name() const {
    return "Antelope";
  }

  std::unique_ptr<core::Organism> Antelope::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<Antelope>(world(), position);
  }

  int Antelope::moveRange() const {
    return 2;
  }

  bool Antelope::tryEscape(const Organism &) {
    if (!world().chance(50)) return false;
    std::optional<core::Position> spot = world()
                                             .randomFreeNeighbour(position());
    if (!spot) return false;
    world().moveOrganism(*this, *spot);
    return true;
  }
}
