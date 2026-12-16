#include "Interactable.h"

Interactable::Interactable(World& world) noexcept : world(world) {}

World& Interactable::getWorld() noexcept { return world; }
const World& Interactable::getWorld() const noexcept { return world; }
