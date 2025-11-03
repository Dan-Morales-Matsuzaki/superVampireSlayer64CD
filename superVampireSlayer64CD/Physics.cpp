#include "Physics.h"
#include "Components.h"
#include "VectorPP.h"
#include <math.h>

VectorPP Physics::GetOverlap(Entity* a_pEntity1, Entity* a_pEntity2)
{
    VectorPP & pos1 = a_pEntity1->getComponent<CompTransform>().vPosition;
    VectorPP & pos2 = a_pEntity2->getComponent<CompTransform>().vPosition;

    VectorPP & halfSize1 = a_pEntity1->getComponent<CompBoundingBox>().vHalfSize;
    VectorPP & halfSize2 = a_pEntity2->getComponent<CompBoundingBox>().vHalfSize;

    float deltaX = std::abs(pos1.x - pos2.x);
    float deltaY = std::abs(pos1.y - pos2.y);

    float overlapX = halfSize1.x + halfSize2.x - deltaX;
    float overlapY = halfSize1.y + halfSize2.y - deltaY;

    return VectorPP( // each 0 if no overlap
        overlapX > 0 ? overlapX : 0,
        overlapY > 0 ? overlapY : 0
    );
}

VectorPP Physics::GetPreviousOverlap(Entity* a_pEntity1, Entity* a_pEntity2) 
{
    VectorPP& pos1 = a_pEntity1->getComponent<CompTransform>().vPrevPos;
    VectorPP& pos2 = a_pEntity2->getComponent<CompTransform>().vPrevPos;

    VectorPP& halfSize1 = a_pEntity1->getComponent<CompBoundingBox>().vHalfSize;
    VectorPP& halfSize2 = a_pEntity2->getComponent<CompBoundingBox>().vHalfSize;

    float deltaX = std::abs(pos1.x - pos2.x);
    float deltaY = std::abs(pos1.y - pos2.y);

    float overlapX = halfSize1.x + halfSize2.x - deltaX;
    float overlapY = halfSize1.y + halfSize2.y - deltaY;

    return VectorPP( // each 0 if no overlap
        overlapX > 0 ? overlapX : 0,
        overlapY > 0 ? overlapY : 0
    );
}
