#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "player.h"
// Types and Structures Definition

// Global Variables Declaration (shared)

// Module Functions Declaration
void UpdateCameraFPS(Camera3D *cam, const Body *body, Vector2 *lookRotation);
void InitializeCamera(Camera3D *cam, const Body *body);

#endif
