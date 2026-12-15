#pragma once

#include <memory>
#include <string_view>

#include "core/Animal.h"
#include "core/SpeciesId.h"

namespace vw::animals {

  class Antelope : public core::Animal {
  public:
    Antelope(core::World &world, const core::Position &position);

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;

    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;

  public:
    bool tryEscape(const Organism &attacker) override;

  protected:
    int moveRange() const override;
  };
}
