#pragma once

#include <memory>
#include <string_view>

#include "core/Plant.h"
#include "core/SpeciesId.h"

namespace vw::plants {

  class Nightshade : public core::Plant {
  public:
    Nightshade(core::World &world, const core::Position &position);

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;

    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;

    void onEaten(core::Organism &eater) override;

  protected:
    int sowAttempts() const override;
  };

}
