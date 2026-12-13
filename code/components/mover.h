# ifndef MOVER_H
# define MOVER_H

# include "component.h"
# include "collider.h"

# include "world/tile.h"

# include "utils/vector.h"
# include "utils/math.h"


class Mover : public Component
{
public:
    Mover() {}
    Mover(Collider* cldr);
    
    void update() override;
    void render() override;
    
    Collider* collider = nullptr; // default
    
    Vector2 velocity;

    float gravity;
    
    bool isGrounded();
    bool isTouchingDirection(Vector2);
    bool isTouchingLeft();
    bool isTouchingRight();

private:
    bool willCollideWithTile(Vector2 amount); // TEMP
    void resolveTileCollision();
    
    bool stepUpHeights(float amt); // automatically step up to few pixel heights (for slopes)
    bool stepDownHeights(float amt);
    // similar to minecraft slabs
};

# endif