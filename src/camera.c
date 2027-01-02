#include "raylib.h"
#include "raymath.h"
#include "camera.h"
// Defines and Macros
#define CROUCH_HEIGHT    0.0f
#define STAND_HEIGHT     1.0f
#define BOTTOM_HEIGHT    0.5f
// Global Variables Definition
Vector2 lookRotation = { 0 };
float headTimer = 0.0f;
Vector2 lean = { 0 };
float headLerp = STAND_HEIGHT;
float walkLerp = 0.0f;
Vector2 sensitivity = { 0.001f, 0.001f };
// Module Variables Definition (local)

// Module Functions Definition
void UpdateCameraFPS(Camera *cam, Vector2 lookRotate) {
    const Vector3 up = (Vector3){ 0.0f, 1.0f, 0.0f };
    const Vector3 targetOffset = (Vector3){ 0.0f, 0.0f, -1.0f };


    // Left and right
    Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, lookRotate.x);

    // Clamp view up
    float maxAngleUp = Vector3Angle(up, yaw);
    maxAngleUp -= 0.001f; // Avoid numerical errors
    if ( -(lookRotate.y) > maxAngleUp) { lookRotate.y = -maxAngleUp; }

    // Clamp view down
    float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
    maxAngleDown *= -1.0f; // Downwards angle is negative
    maxAngleDown += 0.001f; // Avoid numerical errors
    if ( -(lookRotate.y) < maxAngleDown) { lookRotate.y = -maxAngleDown; }

    // Up and down
    Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

    // Rotate view vector around right axis
    float pitchAngle = -lookRotate.y - lean.y;
    pitchAngle = Clamp(pitchAngle, -PI/2 + 0.0001f, PI/2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
    Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

    // Head animation
    // Rotate up direction around forward axis
    float headSin = sinf(headTimer*PI);
    float headCos = cosf(headTimer*PI);
    const float stepRotation = 0.01f;
    cam->up = Vector3RotateByAxisAngle(up, pitch, headSin*stepRotation + lean.x);

    // Camera BOB
    const float bobSide = 0.1f;
    const float bobUp = 0.15f;
    Vector3 bobbing = Vector3Scale(right, headSin*bobSide);
    bobbing.y = fabsf(headCos*bobUp);

    cam->position = Vector3Add(cam->position, Vector3Scale(bobbing, walkLerp));
    cam->target = Vector3Add(cam->position, pitch);
}

