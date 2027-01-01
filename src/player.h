/*
*
* Player Character Controller
*/
#ifndef PLAYER_H
#define PLAYER_H

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
// Body structure
typedef struct 
{
    Vector3 position;
    Vector3 velocity;
    Vector3 dir;
    bool isGrounded;
} Body;

void UpdateBody(Body *body, float rot, char side, char forward,
                bool jumpPressed, bool crouchHold);

#endif
