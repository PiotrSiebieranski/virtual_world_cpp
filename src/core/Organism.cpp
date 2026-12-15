#include "Organism.h"

namespace vw::core {

  Organism::Organism(
      World &world, const Position &position, int strength, int initiative
  )
      : world_(world), position_(position), strength_(strength),
        initiative_(initiative), age_(0), alive_(true) {
  }

  bool Organism::deflectsAttack(const Organism &) const {
    return false;
  }

  void Organism::onEaten(Organism &) {
  }

  int Organism::strength() const {
    return strength_;
  }

  int Organism::initiative() const {
    return initiative_;
  }

  int Organism::age() const {
    return age_;
  }

  bool Organism::isAlive() const {
    return alive_;
  }

  bool Organism::isImmortal() const {
    return false;
  }

  const Position &Organism::position() const {
    return position_;
  }

  void Organism::addStrength(int amount) {
    strength_ += amount;
  }

  void Organism::incrementAge() {
    ++age_;
  }

  void Organism::kill() {
    if (isImmortal()) return;
    alive_ = false;
  }

  World &Organism::world() const {
    return world_;
  }

  void Organism::setPosition(const Position &position) {
    position_ = position;
  }

  bool Organism::tryEscape(const Organism &) {
    return false;
  }

  bool Organism::isImmuneToHogweed() const {
    return false;
  }
}
