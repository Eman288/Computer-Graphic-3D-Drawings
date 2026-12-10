
#include <GL/glut.h>

#include "../common/gl_demo.h"

GLsizei Range = 100;

// 45 degrees per second around X, 30 around Y, 20 around Z.
demo::Spinner spinner(45.0f, 30.0f, 20.0f);


// Advance the rotation from wall-clock time, then request a new frame.
void TimerFunction(int value)
{
    spinner.Tick();

    glutPostRedisplay();

    glutTimerFunc(16, TimerFunction, 1);   // ~60 frames per second
}


// Draw the cone
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Rotate around X, Y and Z axes
    spinner.Apply();

    const GLfloat PI = (GLfloat)M_PI;
    const int SIDE_SEGMENTS = 16;
    const int BASE_SEGMENTS = 32;

    const GLfloat apex[3] = { 0.0f, 0.0f, 50.0f };

    // Draw cone body: the apex sits on +Z, the base circle on z = -50.
    // Vertices are counter-clockwise (apex, p0, p1) so the outside of every
    // triangle survives back-face culling and gets an outward normal.
    for (int i = 0; i < SIDE_SEGMENTS; ++i)
    {
        GLfloat a0 = 2.0f * PI * (GLfloat)i / (GLfloat)SIDE_SEGMENTS;
        GLfloat a1 = 2.0f * PI * (GLfloat)(i + 1) / (GLfloat)SIDE_SEGMENTS;

        GLfloat p0[3] = { 50.0f * cosf(a0), 50.0f * sinf(a0), -50.0f };
        GLfloat p1[3] = { 50.0f * cosf(a1), 50.0f * sinf(a1), -50.0f };

        if (i % 2 == 0)
            glColor3f(1.0f, 0.75f, 0.76f);
        else
            glColor3f(0.5f, 1.0f, 0.5f);

        glBegin(GL_TRIANGLES);
        demo::TriangleNormal(apex, p0, p1);
        glVertex3fv(apex);
        glVertex3fv(p0);
        glVertex3fv(p1);
        glEnd();
    }

    // Draw the circular base. The fan is walked backwards so that the
    // triangles are counter-clockwise when seen from below (-Z, outside).
    glColor3f(0.8f, 0.6f, 1.0f);

    glBegin(GL_TRIANGLE_FAN);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(0.0f, 0.0f, -50.0f);

    for (int i = BASE_SEGMENTS; i >= 0; --i)
    {
        GLfloat angle = 2.0f * PI * (GLfloat)i / (GLfloat)BASE_SEGMENTS;

        glVertex3f(50.0f * cosf(angle), 50.0f * sinf(angle), -50.0f);
    }

    glEnd();

    glutSwapBuffers();
}


// Set OpenGL settings
void Setup(void)
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    // Discard faces pointing away from the camera (all faces are wound CCW).
    demo::EnableBackFaceCulling();

    // One positional light in eye space; the per-face normals give every
    // segment and the base a different shade while the cone rotates.
    demo::EnableLighting(100.0f, 150.0f, 200.0f);
}


// Adjust the view when the window size changes
void ChangeSize(GLsizei w, GLsizei h)
{
    demo::Reshape(w, h, Range, -(GLfloat)Range, (GLfloat)Range);
}



int main(int argc, char* argv[])
{
    glutInit(&argc, argv);

    // Enable double buffering, RGBA colors and depth buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

    glutCreateWindow("3D Cone");

    Setup();

    // Register display and resize functions
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);

    // Start the animation
    glutTimerFunc(16, TimerFunction, 1);

    glutMainLoop();

    return 0;
}
