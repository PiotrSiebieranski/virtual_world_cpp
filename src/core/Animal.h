#pragma once

#include <optional>

#include "Organism.h"
#include "Position.h"

namespace vw::core {

  class Animal : public Organism {
  public:
    // Derive the constructor of Organism
    using Organism::Organism;

    void action() override;
    void collision(Organism &defender) override;

  protected:
    virtual int moveRange() const;
    virtual bool wantsToMove() const;
    virtual bool isAcceptableMove(const Position &target) const;
    virtual std::optional<Position> chooseTarget() const;

  private:
    void breedWith(const Organism &partner);
    void fight(Organism &defender, const Position &targetPosition);
  };

}
