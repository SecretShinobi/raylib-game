#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
// Types and Structures Definition
typedef struct
{
    Vector3 position;
    Vector3 velocity;
    Vector3 dir;
    bool isGrounded;
} Body;

// Global Variables Declaration (shared)

// Module Functions Declaration
void UpdateBody(Body *body, float rot, char side, char forward,
                bool jumpPressed, bool crouchHold);

#endif
