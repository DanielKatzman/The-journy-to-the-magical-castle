#ifndef MAGIC_CASTLE_INTERACTABLE_H
#define MAGIC_CASTLE_INTERACTABLE_H

class World;
class Human;

// A world entity that the hero can meet. The World outlives this entity.
class Interactable {
private:
    World& world; // Non-owning reference. Never delete or replace the World.

protected:
    explicit Interactable(World& world) noexcept;
    World& getWorld() noexcept;
    const World& getWorld() const noexcept;

public:
    Interactable(const Interactable&) = delete;
    Interactable& operator=(const Interactable&) = delete;
    virtual ~Interactable() = default;

    virtual void interact(Human& hero) = 0;
};

#endif // MAGIC_CASTLE_INTERACTABLE_H
