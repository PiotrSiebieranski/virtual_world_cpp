#pragma once

#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "LogLine.h"
#include "Organism.h"
#include "Position.h"

namespace vw::core {

  class World {
  public:
    World(int width, int height);
    World(const World &) = delete;
    World &operator=(const World &) = delete;

    void executeTurn();

    int width() const;
    int height() const;
    bool isInside(const Position &position) const;
    const std::vector<std::string> &messages() const;

    Organism *organismAt(const Position &position) const;
    void addOrganism(std::unique_ptr<Organism> organism);
    void moveOrganism(Organism &organism, const Position &target);
    std::optional<Position> randomFreePosition();

    std::vector<Position> neighbours(
        const Position &center, int distance
    ) const;

    std::optional<Position> randomFreeNeighbour(const Position &center);

    LogLine log();
    int randomInt(int bound);
    bool chance(int percent);

  private:
    std::vector<Organism *> turnOrder() const;
    void removeDead();
    std::size_t index(const Position &position) const;

    int width_;
    int height_;
    std::vector<Organism *> grid_;
    std::vector<std::unique_ptr<Organism>> organisms_;
    std::vector<std::string> messages_;
    std::mt19937 rng_;
  };

}
