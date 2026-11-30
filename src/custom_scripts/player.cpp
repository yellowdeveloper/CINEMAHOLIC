#include <stdio.h>

#include "structs.h"
#include "ImgManager.hpp"
#include "ObjectController.hpp"
#include "InputManager.hpp"
#include "player.hpp"

int passCount = 0;

void DownAnim(ComponentData* cpd, playerData* data) {
    float x = data->atlas_x * 1;
    float y = data->atlas_y * 0;
    SetCompoAnim(cpd, {x, y, 160.0f, 300.0f});
    // if (d_time_sync >= 16.666f) SetCompoAnim(cpd, {x, y, 375.0f, 300.0f});
}

void LeftAnim(ComponentData* cpd, playerData* data) {
    float x = data->atlas_x * 1;
    float y = data->atlas_y * 1;
    SetCompoAnim(cpd, {x, y, 160.0f, 300.0f});
    // if (d_time_sync >= 16.666f) SetCompoAnim(cpd, {x, y, 375.0f, 300.0f});
}

void RightAnim(ComponentData* cpd, playerData* data) {
    float x = data->atlas_x * 1;
    float y = data->atlas_y * 2;
    SetCompoAnim(cpd, {x, y, 160.0f, 300.0f});
    // if (d_time_sync >= 16.666f) SetCompoAnim(cpd, {x, y, 375.0f, 300.0f});
}

void UpAnim(ComponentData* cpd, playerData* data) {
    float x = data->atlas_x * 1;
    float y = data->atlas_y * 3;
    SetCompoAnim(cpd, {x, y, 160.0f, 300.0f});
    // if (d_time_sync >= 16.666f) SetCompoAnim(cpd, {x, y, 375.0f, 300.0f});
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

    float speed = data->speed;

    if (isUpPressed == PRESSED || isWPressed) {
        UpAnim(self, data);
        self->position.y -= speed * deltaTime;
        if (self->position.y < 0) self->position.y = 0.0f;
    }
    else {
        passCount ++;
    }

    if (isLeftPressed == PRESSED || isAPressed) {
        LeftAnim(self, data);
        self->position.x -= speed * deltaTime;
        if (self->position.x < 0) self->position.x = 0.0f;
    }
    else {
        passCount ++;
    }

    if (isDownPressed == PRESSED || isSPressed) {
        DownAnim(self, data);
        self->position.y += speed * deltaTime;
        if (self->position.y > SCREEN_HD_H) self->position.y = SCREEN_HD_H * 1.0f;
    }
    else {
        passCount ++;
    }

    if (isRightPressed == PRESSED || isDPressed) {
        RightAnim(self, data);
        self->position.x += speed * deltaTime;
        if (self->position.x > SCREEN_HD_W) self->position.x = SCREEN_HD_W* 1.0f;
    }
    else {
        passCount ++;
    }

    if (passCount >= 4) {
        SetCompoAnim(self, {80.0f, 0.0f, 160.0f, 300.0f});
        passCount = 0;
    }
    else {
        passCount = 0;
    }
}