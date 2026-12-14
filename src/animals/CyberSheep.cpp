#include "CyberSheep.h"

#include "core/World.h"

namespace vw::animals {

  CyberSheep::CyberSheep(core::World &world, const core::Position &position)
      : Animal(world, position, 11, 4) {
  }

  bool CyberSheep::isImmuneToHogweed() const {
    return true;
  }

  std::optional<core::Position> CyberSheep::chooseTarget() const {
    const core::Organism *hogweed = world().nearestOfSpecies(
        position(), core::SpeciesId::Hogweed
    );

    if (hogweed == nullptr) return Animal::chooseTarget();
    const int dx = hogweed->position().x() - position().x();
    const int dy = hogweed->position().y() - position().y();

    if (std::abs(dx) >= std::abs(dy)) {
      return core::Position(position().x() + (dx > 0 ? 1 : -1), position().y());
    }

    return core::Position(position().x(), position().y() + (dy > 0 ? 1 : -1));
  }

  core::SpeciesId CyberSheep::speciesId() const {
    return core::SpeciesId::CyberSheep;
  }

  char CyberSheep::symbol() const {
    return 'C';
  }

  std::string_view CyberSheep::name() const {
    return "CyberSheep";
  }

  std::unique_ptr<core::Organism> CyberSheep::createOffspring(
      const core::Position &position
  ) const {
    return std::make_unique<CyberSheep>(world(), position);
  }

}
