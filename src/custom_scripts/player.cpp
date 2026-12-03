#include "structs.h"
#include "ImgManager.hpp"
#include "ObjectController.hpp"
#include "InputManager.hpp"
#include "player.hpp"

namespace {
constexpr int PLAYER_FRAME_COUNT = 5;
constexpr float PLAYER_FRAME_INTERVAL_MS = 100.0f;

void UpdatePlayerAnimation(ComponentData* self, playerData* data, int row, float deltaTime) {
    if (row < 0) {
        data->animElapsedMs = 0.0f;
        data->animFrame = 0;
    } else {
        if (row != data->animRow) {
            data->animRow = row;
            data->animFrame = 0;
            data->animElapsedMs = 0.0f;
        }

        data->animElapsedMs += deltaTime;
        while (data->animElapsedMs >= PLAYER_FRAME_INTERVAL_MS) {
            data->animElapsedMs -= PLAYER_FRAME_INTERVAL_MS;
            data->animFrame = (data->animFrame + 1) % PLAYER_FRAME_COUNT;
        }
    }

    SetCompoAnim(self, {
        data->atlas_x * data->animFrame,
        data->atlas_y * data->animRow,
        data->atlas_x,
        data->atlas_y
    });
}
}

void playerMove(ComponentData* self, float deltaTime) {
    playerData* data = (playerData*)self->scriptData;

    KeyState isUpPressed = inputEV.keyStateArr[0x26];
    KeyState isLeftPressed = inputEV.keyStateArr[0x25];
    KeyState isDownPressed = inputEV.keyStateArr[0x28];
    KeyState isRightPressed = inputEV.keyStateArr[0x27];

    KeyState isWPressed = inputEV.keyStateArr[0x57];
    KeyState isAPressed = inputEV.keyStateArr[0x41];
    KeyState isSPressed = inputEV.keyStateArr[0x53];
    KeyState isDPressed = inputEV.keyStateArr[0x44];

    const float distance = data->speed * deltaTime;
    int animRow = -1;

    if (isUpPressed == PRESSED || isWPressed == PRESSED) {
        animRow = 3;
        self->position.y -= distance;
        if (self->position.y < 0.0f) self->position.y = 0.0f;
    }

    if (isLeftPressed == PRESSED || isAPressed == PRESSED) {
        animRow = 1;
        self->position.x -= distance;
        if (self->position.x < 0.0f) self->position.x = 0.0f;
    }

    if (isDownPressed == PRESSED || isSPressed == PRESSED) {
        animRow = 0;
        self->position.y += distance;
        if (self->position.y > SCREEN_HD_H) self->position.y = (float)SCREEN_HD_H;
    }

    if (isRightPressed == PRESSED || isDPressed == PRESSED) {
        animRow = 2;
        self->position.x += distance;
        if (self->position.x > SCREEN_HD_W) self->position.x = (float)SCREEN_HD_W;
    }

    UpdatePlayerAnimation(self, data, animRow, deltaTime);
}