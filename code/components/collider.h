# ifndef COLLIDER_H
# define COLLIDER_H

# include "component.h"

# include "utils/list.h"
# include "utils/vector.h"
# include "gfx/gfx.h"

struct Shape            // !! SAT ALGORITHM ONLY FOR CONVEX POLYGONS
{
    List<Vector2> vertices;

    void draw(Vector2 pos);

    int size();
    bool exists();
};

class Collider : public Component
{
public:
    Collider() {}
    Collider(bool);

    void update() override;
    void render() override;
    
    Shape colliderShape;
    
    bool isCollidingWith(Collider other, Vector2 pos0, Vector2 pos1);
};

# endif