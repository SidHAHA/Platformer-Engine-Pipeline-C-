# include "collider.h"

# include "entities/entity.h"


//              SHAPE

void Shape::draw(Vector2 pos)
{
    for(int i = 0; i < size(); i++)
        Graphics::drawLine(vertices.get(i) + pos, vertices.get((i+1) % size()) + pos);
}

int Shape::size()
{
    return vertices.getSize();
}

bool Shape::exists()
{
    return size() > 0;
}


//              COLLIDER

Collider::Collider(bool)
{
    // TEMP UNIT_SQUARE
    colliderShape.vertices.add(Vector2(0         ,         0));
    colliderShape.vertices.add(Vector2(UNIT_SIZE - 1,         0));
    colliderShape.vertices.add(Vector2(UNIT_SIZE - 1, UNIT_SIZE - 1));
    colliderShape.vertices.add(Vector2(0         , UNIT_SIZE - 1));
}

void Collider::update()
{
    
}

void Collider::render()
{
    Graphics::setColor(255, 0, 0);

    if(m_entity != nullptr)
        colliderShape.draw(m_entity->position);
}


void projectOnAxis(Collider col, Vector2 pos, Vector2 axis, float& min, float& max);

bool Collider::isCollidingWith(Collider other, Vector2 pos0, Vector2 pos1)
{
    // TEMP
    if(colliderShape.size() == 0 || other.colliderShape.size() == 0)
        return false;
    

    for(int i = 0; i < colliderShape.size(); i++)
    {
        Vector2 va = colliderShape.vertices.get(i);
        Vector2 vb = colliderShape.vertices.get((i+1) % colliderShape.size());
        
        // Assuming CLOCKWISE Order of Vertices
        Vector2 edge = vb - va;
        Vector2 axis = Vector2(-edge.y, edge.x); // Normal to Edge
        
        float min0, max0; // 2 Far Points of Projection of This Collider on the Axis
        float min1, max1; // 2 Far Points of Projection of Other Collider on the Axis
        projectOnAxis(*this, pos0, axis, min0, max0);
        projectOnAxis(other, pos1, axis, min1, max1);

        if(min0 > max1 || min1 > max0) // Checking Seperation
            return false; // Seperation Found
    }

    for(int i = 0; i < other.colliderShape.size(); i++)
    {
        Vector2 va = other.colliderShape.vertices.get(i);
        Vector2 vb = other.colliderShape.vertices.get((i+1) % other.colliderShape.size());
        
        // Assuming CLOCKWISE Order of Vertices
        Vector2 edge = vb - va;
        Vector2 axis = Vector2(-edge.y, edge.x); // Normal to Edge
        
        float min0, max0; // 2 Far Points of Projection of This Collider on the Axis
        float min1, max1; // 2 Far Points of Projection of Other Collider on the Axis
        projectOnAxis(*this, pos0, axis, min0, max0);
        projectOnAxis(other, pos1, axis, min1, max1);

        if(min0 > max1 || min1 > max0) // Checking Seperation
            return false; // Seperation Found
    }

    return true; // When no axes has seperation

    // We did the same check twice because we want to check axises respect to both the shape's edges
    // Both calculation only differ in which shape's edge is being used
}

void projectOnAxis(Collider col, Vector2 pos, Vector2 axis, float& min, float& max)
{
    min = +INFINITY;
    max = -INFINITY;

    for(int i = 0; i < col.colliderShape.size(); i++)
    {
        float projection = Vector2::dot(col.colliderShape.vertices.get(i) + pos, axis);

        if(projection > max) max = projection;
        if(projection < min) min = projection;
    }
}