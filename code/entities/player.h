# ifndef PLAYER_H
# define PLAYER_H

# include "entity.h"
# include "gfx/sprite.h"
# include "components/mover.h"
# include "components/collider.h"
# include "components/animator.h"

class Player : public Entity
{
public:
    Player();

    void update() override;
    void render() override;

private:
    Mover* mover = nullptr;
    Collider* collider = nullptr;
    Animator* animator = nullptr;

    float acceleration = 0.0f;
    float walkAcc = 0.1f, turnAcc = 0.4f;
    float friction = 0.1f;
    float maxSpeed = 4.0f;

    // Vector2 move_input = Vector2(0, 0);
    Vector2 direction = Vector2(-1, 0); // why was this (0, -1) and not (-1, 0) ???
};

# endif