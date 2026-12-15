#include <vector>

#include "Animal.h"
#include "World.h"

namespace vw::core {

  void Animal::action() {
    if (!wantsToMove()) return;
    std::optional<Position> target = chooseTarget();
    if (!target) return;

    Organism *occupant = world().organismAt(*target);

    if (occupant == nullptr) {
      world().moveOrganism(*this, *target);
    } else {
      collision(*occupant);
    }
  }

  void Animal::collision(Organism &defender) {
    if (defender.speciesId() == speciesId()) {
      breedWith(defender);
      return;
    }

    if (defender.deflectsAttack(*this)) {
      world().log() << defender.name() << " deflected the attack of " << name();
      return;
    }

    const Position targetPosition = defender.position();
    if (defender.tryEscape(*this)) {
      world().log() << defender.name() << " escaped from " << name();
      world().moveOrganism(*this, targetPosition);
      return;
    }

    fight(defender, targetPosition);
  }

  int Animal::moveRange() const {
    return 1;
  }

  bool Animal::wantsToMove() const {
    return true;
  }

  bool Animal::isAcceptableMove(const Position &) const {
    return true;
  }

  std::optional<Position> Animal::chooseTarget() const {
    std::vector<Position> candidates;
    for (const Position &candidate :
         world().neighbours(position(), moveRange())) {
      if (isAcceptableMove(candidate)) candidates.push_back(candidate);
    }

    if (candidates.empty()) return std::nullopt;
    return candidates[world().randomInt(static_cast<int>(candidates.size()))];
  }

  void Animal::breedWith(const Organism &) {
    std::optional<Position> spot = world().randomFreeNeighbour(position());
    if (!spot) return;
    world().addOrganism(createOffspring(*spot));
    world().log() << name() << " bred";
  }

  void Animal::fight(Organism &defender, const Position &targetPosition) {
    if (strength() < defender.strength()) {
      kill();
      if (isAlive()) {
        world().log() << name() << " survived the attack on "
                      << defender.name();
      } else {
        world().log() << defender.name() << " killed " << name();
      }
      return;
    }

    defender.onEaten(*this);
    defender.kill();

    if (defender.isAlive()) {
      world().log() << defender.name() << " survived the attack of " << name();
      return;
    }

    world().log() << name() << " killed " << defender.name();
    if (isAlive()) world().moveOrganism(*this, targetPosition);
  }

}
