#ifndef PLAYER_H
#define PLAYER_H

// Types and Structures Definition
typedef struct
{
    Vector3 position;
    Vector3 velocity;
    Vector3 dir;
    bool isGrounded;
} Body;

// Global Variables Declaration (shared)
extern Body player;

// Module Functions Declaration
void UpdateBody(Body *body, float rot, char side, char forward,
                bool jumpPressed, bool crouchHold);
Vector3 GetBodyPosition();

#endif
