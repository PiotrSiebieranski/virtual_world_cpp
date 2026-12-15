// Human.h
#pragma once

#include <memory>
#include <optional>
#include <string_view>

#include "core/Animal.h"
#include "core/Direction.h"
#include "core/SpeciesId.h"

namespace vw::animals {

  class Human : public core::Animal {
  public:
    Human(core::World &world, const core::Position &position);

    void action() override;

    void setDirection(core::Direction direction);
    void activateAbility();
    bool isAbilityActive() const;

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;
    bool isImmortal() const override;
    bool tryEscape(const Organism &attacker) override;

    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;

  protected:
    std::optional<core::Position> chooseTarget() const override;

  private:
    void tickAbility();

    std::optional<core::Direction> direction_;
    int activeTurnsLeft_ = 0;
    int cooldownTurnsLeft_ = 0;
  };

}
