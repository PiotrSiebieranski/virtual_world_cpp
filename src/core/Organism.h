#pragma once

#include <memory>
#include <string_view>

#include "Position.h"
#include "SpeciesId.h"

namespace vw::core {

  class World;

  class Organism {
  public:
    Organism(
        World &world, const Position &position, int strength, int initiative
    );

    virtual ~Organism() = default;

    virtual void action() = 0;
    virtual void collision(Organism &defender) = 0;

    virtual SpeciesId speciesId() const = 0;
    virtual char symbol() const = 0;
    virtual std::string_view name() const = 0;

    virtual std::unique_ptr<Organism> createOffspring(
        const Position &position
    ) const = 0;

    virtual bool deflectsAttack(const Organism &attacker) const;
    virtual bool tryEscape(const Organism &attacker);
    virtual void onEaten(Organism &eater);
    virtual bool isImmuneToHogweed() const;
    virtual bool isImmortal() const;

    int strength() const;
    int initiative() const;
    int age() const;
    bool isAlive() const;
    const Position &position() const;

    void addStrength(int amount);
    void incrementAge();
    void kill();

  protected:
    World &world() const;

  private:
    friend class World;

    void setPosition(const Position &position);

    World &world_;
    Position position_;
    int strength_;
    int initiative_;
    int age_;
    bool alive_;
  };

}
