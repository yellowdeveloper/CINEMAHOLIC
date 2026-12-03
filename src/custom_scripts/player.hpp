#ifndef Player_H
#define Player_H

struct playerData {
    float speed;

    float atlas_x;
    float atlas_y;

    float animElapsedMs;
    int animFrame;
    int animRow;
};

void playerMove(ComponentData* self, float deltaTime);

#endif /* Player_H */
