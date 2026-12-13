#pragma once

#include <memory>
#include <string>

#include "../core/Animal.h"
#include "../core/SpeciesId.h"

namespace vw::animals {

  class Wolf : public core::Animal {
  public:
    Wolf(core::World &world, const core::Position &position);

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;
    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;
  };

}
