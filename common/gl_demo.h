#pragma once

// Small helpers shared by every demo in this repository.
//
// Header-only on purpose: the existing Visual Studio projects do not have to
// be edited in order to pick up a new translation unit, and the CMake build
// simply includes this directory.

#include <GL/glut.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace demo {

// Viewport plus an aspect-correct orthographic projection, so the drawing is
// never stretched when the window is resized. Pass (-range, range) as the
// depth range for solid shapes, (-1, 1) for flat 2D scenes.
inline void Reshape(GLsizei w, GLsizei h, GLsizei halfRange,
                    GLfloat zNear, GLfloat zFar)
{
    if (w <= 0) w = 1;
    if (h <= 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const GLfloat range = (GLfloat)halfRange;

    if (w <= h)
        glOrtho(-range, range,
                -range * (GLfloat)h / (GLfloat)w,
                 range * (GLfloat)h / (GLfloat)w,
                 zNear, zFar);
    else
        glOrtho(-range * (GLfloat)w / (GLfloat)h,
                 range * (GLfloat)w / (GLfloat)h,
                -range, range,
                 zNear, zFar);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// One positional light and flat per-face shading. Call it once from Setup()
// while the model-view matrix is still the identity, so the light is defined
// in eye space.
inline void EnableLighting(GLfloat x, GLfloat y, GLfloat z)
{
    const GLfloat lightPos[] = { x, y, z, 1.0f };
    const GLfloat ambient[]  = { 0.35f, 0.35f, 0.35f, 1.0f };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glShadeModel(GL_FLAT);
}

// Discard faces that point away from the camera. Requires every face to be
// listed counter-clockwise when seen from the outside.
inline void EnableBackFaceCulling()
{
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

// Flat normal of the triangle (a, b, c): normalised, then sent to glNormal3f.
inline void TriangleNormal(const GLfloat a[3], const GLfloat b[3], const GLfloat c[3])
{
    const GLfloat u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    const GLfloat v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
    GLfloat n[3] = { u[1] * v[2] - u[2] * v[1],
                     u[2] * v[0] - u[0] * v[2],
                     u[0] * v[1] - u[1] * v[0] };
    const GLfloat len = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);

    if (len > 0.0f)
    {
        n[0] /= len;
        n[1] /= len;
        n[2] /= len;
    }

    glNormal3f(n[0], n[1], n[2]);
}

// Continuous, wall-clock driven rotation around the three axes.
//
// The angles grow without bounds and glRotatef wraps them internally, so the
// shape always spins in the same direction. Speed is expressed in degrees per
// second, which keeps the animation identical no matter how often the GLUT
// timer actually fires.
struct Spinner
{
    GLfloat x, y, z;                 // current angles, in degrees
    GLfloat speedX, speedY, speedZ;  // degrees per second
    int     lastTick;                // GLUT_ELAPSED_TIME of the previous tick

    Spinner(GLfloat speedX_, GLfloat speedY_, GLfloat speedZ_)
        : x(0.0f), y(0.0f), z(0.0f),
          speedX(speedX_), speedY(speedY_), speedZ(speedZ_),
          lastTick(0)
    {
    }

    void Tick()
    {
        const int now = glutGet(GLUT_ELAPSED_TIME);

        if (lastTick == 0)
        {
            lastTick = now;   // the first tick only establishes the time base
            return;
        }

        GLfloat dt = (GLfloat)(now - lastTick) / 1000.0f;
        lastTick = now;

        // A stalled window (drag, resize, ...) must not fast-forward.
        if (dt > 0.1f)
            dt = 0.1f;

        x = fmodf(x + speedX * dt, 360.0f);
        y = fmodf(y + speedY * dt, 360.0f);
        z = fmodf(z + speedZ * dt, 360.0f);
    }

    void Apply() const
    {
        glRotatef(x, 1.0f, 0.0f, 0.0f);
        glRotatef(y, 0.0f, 1.0f, 0.0f);
        glRotatef(z, 0.0f, 0.0f, 1.0f);
    }
};

} // namespace demo
