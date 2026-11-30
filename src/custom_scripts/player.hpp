#ifndef Player_H
#define Player_H

struct playerData {
    float speed;

    float atlas_x;
    float atlas_y;
};

void playerMove(ComponentData* self, float deltaTime);

#endif /* Player_H */