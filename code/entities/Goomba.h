# ifndef GOOMBA_H
# define GOOMBA_H

# include "entity.h"
# include "gfx/sprite.h"
# include "components/mover.h"
# include "components/collider.h"
# include "components/animator.h"



class Goomba : public Entity
{
public:
    Goomba();

    void update() override;
    void render() override;

private:
    Mover* mover = nullptr;
    Collider* collider = nullptr;
    Animator* animator = nullptr;

    Vector2 speed = Vector2(1, 0);
    Vector2 direction = Vector2(-1, 0);
};

# endif