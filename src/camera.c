#include "raylib.h"
#include "raymath.h"
#include "camera.h"
#include "player.h"

// Defines and Macros
#define CROUCH_HEIGHT   0.0f
#define STAND_HEIGHT    1.0f
#define BOTTOM_HEIGHT   0.5f
#define OFFSET_VECTOR   (Vector3) { 0.0f, (BOTTOM_HEIGHT + headLerp), 0.0f }

// Global Variables Definition

// Module Variables Definition (local)
static float headTimer = 0.0f;
static float headLerp = 1.0f;
static float walkLerp = 0.0f;
static Vector2 lean = { 0 };

// Module Functions Declaration
static void AnimateCamera(Camera3D *cam, Vector3 up, Vector3 pitch, Vector3 right);

// Module Functions Definition
void UpdateCameraFPS(Camera3D *cam, const Body *body, Vector2 *lookRotation)
{
  const Vector3 up = (Vector3){ 0.0f, 1.0f, 0.0f };
  const Vector3 targetOffset = (Vector3){ 0.0f, 0.0f, -1.0f };

  // TODO: Replace with module that handles inputs
  char sideway = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
  char forward = (IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
  bool crouching = IsKeyDown(KEY_LEFT_CONTROL);

  float delta = GetFrameTime();
  headLerp = Lerp(headLerp, (crouching ? CROUCH_HEIGHT : STAND_HEIGHT), 20.0f*delta);
  cam->position = Vector3Add(body->position, OFFSET_VECTOR);

  if (body->isGrounded && ((forward != 0) || (sideway != 0)))
  {
      headTimer += delta*3.0f;
      walkLerp = Lerp(walkLerp, 1.0f, 10.0f*delta);
      cam->fovy = Lerp(cam->fovy, 55.0f, 5.0f*delta);
  }
  else
  {
      walkLerp = Lerp(walkLerp, 0.0f, 10.0f*delta);
      cam->fovy = Lerp(cam->fovy, 60.0f, 5.0f*delta);
  }

  lean.x = Lerp(lean.x, sideway*0.02f, 10.0f*delta);
  lean.y = Lerp(lean.y, forward*0.015f, 10.0f*delta);

  // Left and right
  Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, lookRotation->x);

  // Clamp view up
  float maxAngleUp = Vector3Angle(up, yaw);
  maxAngleUp -= 0.001f; // Avoid numerical errors
  if ( -(lookRotation->y) > maxAngleUp) { lookRotation->y = -maxAngleUp; }

  // Clamp view down
  float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
  maxAngleDown *= -1.0f; // Downwards angle is negative
  maxAngleDown += 0.001f; // Avoid numerical errors
  if ( -(lookRotation->y) < maxAngleDown) { lookRotation->y = -maxAngleDown; }

  // Up and down
  Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

  // Rotate view vector around right axis
  float pitchAngle = -lookRotation->y - lean.y;
  pitchAngle = Clamp(pitchAngle, -PI/2 + 0.0001f, PI/2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
  Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

  AnimateCamera(cam, up, pitch, right);
}

void InitializeCamera(Camera3D *cam, const Body *body)
{
    cam->fovy = 60.0f;
    cam->position = Vector3Add(body->position, OFFSET_VECTOR);
}

static void AnimateCamera(Camera3D *cam, Vector3 up, Vector3 pitch, Vector3 right)
{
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
