#ifndef CAMERA_H
#define CAMERA_H

// Types and Structures Definition

// Global Variables Declaration (shared)
extern Camera camera;
extern Vector2 lookRotation;
extern float headTimer;
extern float walkLerp;
extern float headLerp;
extern Vector2 lean; 
extern Vector2 sensitivity; 

void UpdateCameraFPS(Camera *cam, Vector2 lookRotate);

#endif
