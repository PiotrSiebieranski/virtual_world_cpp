#pragma once

#include <memory>
#include <optional>
#include <string_view>

#include "core/Animal.h"
#include "core/SpeciesId.h"

namespace vw::animals {

  class CyberSheep : public core::Animal {
  public:
    CyberSheep(core::World &world, const core::Position &position);

    bool isImmuneToHogweed() const override;

    core::SpeciesId speciesId() const override;
    char symbol() const override;
    std::string_view name() const override;
    std::unique_ptr<core::Organism> createOffspring(
        const core::Position &position
    ) const override;

  protected:
    std::optional<core::Position> chooseTarget() const override;
  };

}
