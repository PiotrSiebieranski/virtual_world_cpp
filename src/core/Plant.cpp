#include "Plant.h"

#include "World.h"

namespace vw::core {

  Plant::Plant(World &world, const Position &position, int strength)
      : Organism(world, position, strength, 0) {
  }

  void Plant::action() {
    for (int attempt = 0; attempt < sowAttempts(); ++attempt) {
      if (world().chance(sowChance())) sow();
    }
  }

  void Plant::collision(Organism &) {
    // Plants are passive: they never attack, so there is nothing to do here.
  }

  int Plant::sowChance() const {
    return 10;
  }

  int Plant::sowAttempts() const {
    return 1;
  }

  void Plant::sow() {
    std::optional<Position> spot = world().randomFreeNeighbour(position());
    if (!spot) { return; }
    world().addOrganism(createOffspring(*spot));
    world().log() << name() << " spread";
  }

}
