#include <stdexcept>

#include "Human.h"

#include "core/World.h"

namespace vw::animals {

  Human::Human(core::World &world, const core::Position &position)
      : Animal(world, position, 5, 4) {
  }

  void Human::action() {
    Animal::action();
    direction_.reset();
    tickAbility();
  }

  void Human::setDirection(core::Direction direction) {
    direction_ = direction;
  }

  void Human::activateAbility() {
    if (activeTurnsLeft_ > 0) {
      world().log() << "Ability is already active";
    } else if (cooldownTurnsLeft_ > 0) {
      world().log() << "Ability recharges for " << cooldownTurnsLeft_
                    << " more turns";
    } else {
      activeTurnsLeft_ = 5;
      world().log() << "Ability activated";
    }
  }

  bool Human::isAbilityActive() const {
    return activeTurnsLeft_ > 0;
  }

  void Human::tickAbility() {
    if (activeTurnsLeft_ > 0) {
      --activeTurnsLeft_;
      if (activeTurnsLeft_ == 0) {
        cooldownTurnsLeft_ = 5;
        world().log() << "Ability ended";
      }
    } else if (cooldownTurnsLeft_ > 0) {
      --cooldownTurnsLeft_;
    }
  }

  std::optional<core::Position> Human::chooseTarget() const {
    if (!direction_) { return std::nullopt; }
    int dx = 0;
    int dy = 0;
    switch (*direction_) {
      case core::Direction::Up: dy = -1; break;
      case core::Direction::Down: dy = 1; break;
      case core::Direction::Left: dx = -1; break;
      case core::Direction::Right: dx = 1; break;
    }

    const core::Position target(
        position().x() + dx * moveRange(), position().y() + dy * moveRange()
    );

    if (!world().isInside(target)) { return std::nullopt; }
    return target;
  }

  core::SpeciesId Human::speciesId() const {
    return core::SpeciesId::Human;
  }

  char Human::symbol() const {
    return 'H';
  }

  std::string_view Human::name() const {
    return "Human";
  }

  bool Human::isImmortal() const {
    return isAbilityActive();
  }

  std::unique_ptr<core::Organism> Human::createOffspring(
      const core::Position &
  ) const {
    throw std::logic_error("Human cannot breed");
  }

  bool Human::tryEscape(const core::Organism &attacker) {
    if (!isAbilityActive() || attacker.strength() <= strength()) {
      return false;
    }

    const std::optional<core::Position>
        spot = world().randomFreeNeighbour(position());

    if (!spot) return false;
    world().log() << name() << " evaded " << attacker.name();
    world().moveOrganism(*this, *spot);
    return true;
  }

}
