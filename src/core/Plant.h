#pragma once

#include "Organism.h"
#include "Position.h"

namespace vw::core {

  class Plant : public Organism {
  public:
    Plant(World &world, const Position &position, int strength);

    void action() override;
    void collision(Organism &defender) override;

  protected:
    virtual int sowChance() const;
    virtual int sowAttempts() const;

  private:
    void sow();
  };

}
