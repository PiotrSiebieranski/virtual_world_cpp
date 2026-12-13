#pragma once

#include <memory>
#include <string>
#include <string_view>

#include "../core/Animal.h"
#include "../core/SpeciesId.h"

namespace vw::animals {

  class Fox : public core::Animal {
  public:
    Fox(core::World &world, const core::Position &position);

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;
    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;

  protected:
    bool isAcceptableMove(const core::Position &target) const override;
  };

}
