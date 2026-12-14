#include <algorithm>
#include <array>
#include <stdexcept>
#include <utility>

#include "World.h"

namespace vw::core {

  World::World(int width, int height)
      : width_(width), height_(height), rng_(std::random_device{}()) {
    if (width <= 0 || height <= 0) {
      throw std::invalid_argument("World dimensions must be positive");
    }

    grid_.assign(static_cast<std::size_t>(width) * height, nullptr);
  }

  void World::executeTurn() {
    messages_.clear();
    for (Organism *organism : turnOrder()) {
      if (organism->isAlive()) organism->action();
    }

    for (const auto &organism : organisms_) {
      if (organism->isAlive()) organism->incrementAge();
    }

    removeDead();
  }

  int World::width() const {
    return width_;
  }

  int World::height() const {
    return height_;
  }

  bool World::isInside(const Position &position) const {
    return position.x() >= 0 && position.x() < width_ && position.y() >= 0 &&
           position.y() < height_;
  }

  const std::vector<std::string> &World::messages() const {
    return messages_;
  }

  Organism *World::organismAt(const Position &position) const {
    if (!isInside(position)) return nullptr;
    Organism *occupant = grid_[index(position)];
    if (occupant == nullptr || !occupant->isAlive()) return nullptr;
    return occupant;
  }

  void World::addOrganism(std::unique_ptr<Organism> organism) {
    const Position &position = organism->position();
    if (!isInside(position)) {
      throw std::out_of_range("Organism placed outside of the world");
    }

    if (organismAt(position) != nullptr) {
      throw std::logic_error("Organism placed on an occupied field");
    }

    grid_[index(position)] = organism.get();
    organisms_.push_back(std::move(organism));
  }

  void World::moveOrganism(Organism &organism, const Position &target) {
    if (!isInside(target)) {
      throw std::out_of_range("Organism moved outside of the world");
    }

    if (organismAt(target) != nullptr) {
      throw std::logic_error("Organism moved onto an occupied field");
    }

    Organism *&oldSlot = grid_[index(organism.position())];
    if (oldSlot == &organism) { oldSlot = nullptr; }
    grid_[index(target)] = &organism;
    organism.setPosition(target);
  }

  std::vector<Position> World::neighbours(
      const Position &center, int distance
  ) const {
    const std::array<std::pair<int, int>, 4> directions{
      { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } }
    };

    std::vector<Position> result;
    for (const auto &[dx, dy] : directions) {
      Position
          candidate(center.x() + dx * distance, center.y() + dy * distance);

      if (isInside(candidate)) result.push_back(candidate);
    }

    return result;
  }

  std::optional<Position> World::randomFreeNeighbour(const Position &center) {
    std::vector<Position> free;

    for (const Position &candidate : neighbours(center, 1)) {
      if (organismAt(candidate) == nullptr) free.push_back(candidate);
    }

    if (free.empty()) return std::nullopt;
    return free[randomInt(static_cast<int>(free.size()))];
  }

  LogLine World::log() {
    return LogLine(messages_);
  }

  int World::randomInt(int bound) {
    return std::uniform_int_distribution<int>(0, bound - 1)(rng_);
  }

  bool World::chance(int percent) {
    return randomInt(100) < percent;
  }

  std::vector<Organism *> World::turnOrder() const {
    std::vector<Organism *> order;
    order.reserve(organisms_.size());
    for (const auto &organism : organisms_) order.push_back(organism.get());

    std::stable_sort(
        order.begin(), order.end(), [](const Organism *a, const Organism *b) {
          if (a->initiative() != b->initiative()) {
            return a->initiative() > b->initiative();
          }

          return a->age() > b->age();
        }
    );
    return order;
  }

  void World::removeDead() {
    for (Organism *&slot : grid_) {
      if (slot != nullptr && !slot->isAlive()) slot = nullptr;
    }

    organisms_.erase(
        std::remove_if(
            organisms_.begin(), organisms_.end(),
            [](const auto &organism) { return !organism->isAlive(); }
        ),
        organisms_.end()
    );
  }

  std::size_t World::index(const Position &position) const {
    return static_cast<std::size_t>(position.y()) * width_ + position.x();
  }

  std::optional<Position> World::randomFreePosition() {
    std::vector<Position> free;
    for (int y = 0; y < height_; ++y) {
      for (int x = 0; x < width_; ++x) {
        const Position candidate(x, y);
        if (organismAt(candidate) == nullptr) free.push_back(candidate);
      }
    }

    if (free.empty()) { return std::nullopt; }
    return free[randomInt(static_cast<int>(free.size()))];
  }

  Organism *World::nearestOfSpecies(
      const Position &from, SpeciesId species
  ) const {
    Organism *best = nullptr;
    int bestDistance = 0;

    for (const auto &organism : organisms_) {
      if (!organism->isAlive() || organism->speciesId() != species) {
        continue;
      }

      const int distance = std::abs(organism->position().x() - from.x()) +
                           std::abs(organism->position().y() - from.y());

      if (best == nullptr || distance < bestDistance) {
        best = organism.get();
        bestDistance = distance;
      }
    }

    return best;
  }
}
