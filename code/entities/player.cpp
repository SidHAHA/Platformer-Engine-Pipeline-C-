# include "player.h"
# include "core/inputs.h"
# include "utils/math.h"

Player::Player()
{
    // position = Vector2(DISPLAY_WIDTH - UNIT_SIZE, 3 * UNIT_SIZE);

    // collider = add(Collider(true));
    collider = add(Collider());
    collider->colliderShape.vertices.add(Vector2(4, 14));
    collider->colliderShape.vertices.add(Vector2(4+8-1, 14));
    collider->colliderShape.vertices.add(Vector2(4+8-1, 14+18-1));
    collider->colliderShape.vertices.add(Vector2(4, 14+18-1));

    mover = add(Mover(collider));
    mover->gravity = 0.25f;

    mover->velocity.y = -5.0f;

    // animations
    SpriteSheet ss;
    ss.load("assets/mariosheet.png");
    
    animator = add(Animator());
    animator->createAnimation("idle", 0);
    animator->addFrame("idle", ss.get(0, 0, 1, 2));
    animator->createAnimation("jump", 0);
    animator->addFrame("jump", ss.get(1, 0, 1, 2));
    animator->createAnimation("fall", 0);
    animator->addFrame("fall", ss.get(2, 0, 1, 2));
    animator->createAnimation("run", 5);
    animator->addFrame("run", ss.get(3, 0, 1, 2));
    animator->addFrame("run", ss.get(4, 0, 1, 2));

    animator->setAnimation("idle");

    icon = ss.get(0, 0, 1, 2); // This Line is initialized ONLY FOR EDITOR ICON DISPLAY
}

void Player::update()
{
    // Sprinting

    if(Input::pressingKey(KeyCode::keyD))
    {
        direction.x = +1;
        acceleration = +walkAcc;

        if(sign(mover->velocity.x) == -1)
            acceleration = turnAcc;
    }
    else if(Input::pressingKey(KeyCode::keyA))
    {
        direction.x = -1;
        acceleration = -walkAcc;

        if(sign(mover->velocity.x) == +1)
            acceleration = -turnAcc;
    }
    else
    {
        acceleration = 0;
        
        if(absolute(mover->velocity.x) > friction)
            acceleration = -sign(mover->velocity.x) * friction;
        else mover->velocity.x = 0;
    }

    
    // TEMP: Vertical Flying for collision debug
    
    // if(Input::pressingKey(KeyCode::keyW))
    //     mover->velocity.y = -1.0f;
    // else if(Input::pressingKey(KeyCode::keyS))
    //     mover->velocity.y = +1.0f;
    // else
    //     mover->velocity.y = 0.0f;
    

    // Jump

    if(Input::pressingKey(KeyCode::keySpace) && mover->velocity.y >= 0)
    {
        mover->velocity.y = -6.0f;
    }


    // Kinematics

    mover->velocity.x += acceleration;

    if(absolute(mover->velocity.x) > maxSpeed)
        mover->velocity.x = maxSpeed * sign(mover->velocity.x);
    
    if(absolute(mover->velocity.y) > 8.0f)
        mover->velocity.y = 8.0f * sign(mover->velocity.y);

    
    // manually updating instead of Entity::update()
    mover->update();


    // Animator

    if(mover->isGrounded())
    {
        if(mover->velocity.x != 0)
            animator->setAnimation("run");
        else
            animator->setAnimation("idle");
    }
    else if(mover->velocity.y < 0)
        animator->setAnimation("jump");
    else if(mover->velocity.y > 0)
        animator->setAnimation("fall");
        
    animator->updateXDir(direction.x);
    animator->update();
}

void Player::render()
{
    // sprite.draw(position - Vector2(0, UNIT_SIZE));

    animator->render();
    // collider->render();

    // Entity::render();
}