# include "Goomba.h"

Goomba::Goomba()
{
    collider = add(Collider());
    collider->colliderShape.vertices.add(Vector2(0, 0));
    collider->colliderShape.vertices.add(Vector2(16-1, 0));
    collider->colliderShape.vertices.add(Vector2(16-1, 16-1));
    collider->colliderShape.vertices.add(Vector2(0, 16-1));
    
    mover = add(Mover(collider));
    mover->gravity = 0.2f;

    SpriteSheet ss;
    ss.load("assets/goombasheet.png");

    animator = add(Animator());
    animator->createAnimation("walk", 15);
    animator->addFrame("walk", ss.get(0, 0));
    animator->addFrame("walk", ss.get(1, 0));

    animator->setAnimation("walk");

    icon = ss.get(0, 0);
}

void Goomba::update()
{
    mover->velocity.x = speed.x * direction.x;

    if(mover->isTouchingDirection(direction))
        direction.x *= -1;

    mover->update();

    animator->updateXDir(direction.x);
    animator->update();
}

void Goomba::render()
{
    animator->render();
}