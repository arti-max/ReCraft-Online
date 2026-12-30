#pragma once
#include "model/Vec3D.hpp"
#include "Entity.hpp"

class HitResult {
public:
    int type = 0;
    int x = 0;
    int y = 0;
    int z = 0; 
    int f = 0;
    int entityPos = 0;
    Vec3D vec;
    Entity* e;

    HitResult(int type, int x, int y, int z, int f, Vec3D tilepos) :
        type(type), x(x), y(y), z(z), f(f), entityPos(0), vec(tilepos.x, tilepos.y, tilepos.z) {}

    HitResult(Entity* e) :
        entityPos(1), e(e) {}

    bool isCloserThan(Entity* target, HitResult* o, int editMode) {
        float dist = this->distanceTo(target, 0);
        float dist2 = o->distanceTo(target, 0);
        if (dist < dist2) {
            return true;
        } else {
            dist = this->distanceTo(target, editMode);
            dist2 = o->distanceTo(target, editMode);
            return dist < dist2;
        }
    }
private:
    float distanceTo(Entity* target, int editMode){
        int prevX = this->x;
        int prevY = this->y;
        int prevZ = this->z;
        if (editMode == 1) {
            if (this->f == 0) --prevY;
            if (this->f == 1) ++prevY;
            if (this->f == 2) --prevZ;
            if (this->f == 3) ++prevZ;
            if (this->f == 4) --prevX;
            if (this->f == 5) ++prevX;
        }

        float motionX = (float)prevX - target->x;
        float motionY = (float)prevY - target->y;
        float motionZ = (float)prevZ - target->z;
        return motionX*motionX + motionY*motionY + motionZ*motionZ;
    }
};