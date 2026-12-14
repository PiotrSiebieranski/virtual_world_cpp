#pragma once

#include <memory>
#include <string_view>

#include "core/Plant.h"
#include "core/SpeciesId.h"

namespace vw::plants {

  class Hogweed : public core::Plant {
  public:
    Hogweed(core::World &world, const core::Position &position);

    void action() override;
    void onEaten(core::Organism &eater) override;

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;
    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;
  };

}
