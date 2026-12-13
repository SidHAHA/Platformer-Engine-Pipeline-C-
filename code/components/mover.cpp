# include "mover.h"
# include "entities/entity.h"
# include "world/room.h"
# include "core/game.h"

# include <string.h>

Mover::Mover(Collider* cldr)
{
    collider = cldr;
}

void Mover::update()
{
    velocity.y += gravity;
    
    resolveTileCollision();
    // willCollideWithTile(velocity);
    
    m_entity->position += velocity;
}

void Mover::render()
{
    Graphics::setColor(255,0,255);
    // collider->colliderShape.draw(m_entity->position + Vector2(velocity.x, -1));
}

// 

bool Mover::isGrounded()
{
    return willCollideWithTile(Vector2(0, 1));
}

bool Mover::isTouchingDirection(Vector2 dir)
{
    return willCollideWithTile(dir);
}

bool Mover::isTouchingLeft()
{
    return willCollideWithTile(Vector2(-1, 0));
}

bool Mover::isTouchingRight()
{
    return willCollideWithTile(Vector2(+1, 0));
}


// Physics

bool Mover::willCollideWithTile(Vector2 amount)
{
    if(collider == nullptr)
        return false;
    
    // TODO: instead of tile dedicated, make this a general thing with ANY THING (entity/tile) with collider
    
    // TEMP
    for(int j = 0; j < m_entity->room()->heightUnit; j++)
    {
        for(int i = 0; i < m_entity->room()->widthUnit; i++)
        {
            if(collider->isCollidingWith(
                m_entity->room()->tileMap[i+j*m_entity->room()->widthUnit]->collider,
                m_entity->position + amount,
                Vector2(i, j) * UNIT_SIZE
            ))
            {
                // printf("An entity colliding! at %u,%u\n", i, j);
                return true;
            }
        }
    }

    return false;
}

void Mover::resolveTileCollision()
{
    if(!willCollideWithTile(velocity))
        return;

    // Horizontal Resolving

    float xMove = velocity.x;

    while (
        !stepDownHeights(xMove) &&
        willCollideWithTile(Vector2(xMove, 0))
        && absolute(xMove) > 0
        // && !stepDownHeights(xMove)
    )
    {
        if(stepUpHeights(xMove) == true)
            break;  // Stop Resolving
        
        else        // Resolving
        {
            xMove = (absolute(xMove) - 1) * sign(xMove); // Reducing xMove by 1 in its Direction
            
            if(sign(xMove) == -sign(velocity.x))
                xMove = 0;
        }
    }

    velocity.x = xMove;


    // Vertical Resolving

    float yMove = velocity.y;
    
    while(willCollideWithTile(Vector2(xMove, yMove)) && absolute(yMove) > 0)
    {
        yMove = (absolute(yMove) - 1) * sign(yMove); // Reducing yMove by 1 in its Direction
        
        if(sign(yMove) == -sign(velocity.y))
            yMove = 0;
    }
    
    velocity.y = yMove;
}

bool Mover::stepUpHeights(float amt)
{
    // TODO: add grounded check, and do this only when grounded

    int steppableHeight = 2; // can step upto 2 pixel height differences

    for(int ht = 1; ht < steppableHeight + 1; ht++)
    {
        if(!willCollideWithTile(Vector2(amt, -ht)))
        {
            m_entity->position.y -= ht;
            // m_entity->position.x += amt;

            return true; // TRUE If Stepped Up Collision Free
        }
    }

    return false;
}

bool Mover::stepDownHeights(float amt)
{
    // FIXME: no step down when amt goes beyond step width

    int steppableHeight = 2;

    for(int ht = 1; ht < steppableHeight + 1; ht++)
    {
        if (
            !willCollideWithTile(Vector2(amt, ht))          // available space ahead
            && willCollideWithTile(Vector2(amt, ht + 1))    // but collides 1 pixel below
        )
        {
            // => step available

            m_entity->position.y += ht;
            
            return true;
        }
    }
    
    return false;
}