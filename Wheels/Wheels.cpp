
#include <GL/glut.h>

#include "../common/gl_demo.h"

// How far the wheels move and rotate per arrow-key press.
const GLfloat MOVE_STEP = 5.0f;
const GLfloat ROTATION_STEP = 5.0f;

// Wheel geometry.
const GLfloat WHEEL_RADIUS = 80.0f;
const int WHEEL_SEGMENTS = 44;

GLfloat xRot = 0.0f;

GLfloat positionXw1 = -100.0f;
GLfloat positionXw2 = 100.0f;


// Control rotation using arrow keys
void SpecialKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
    {
        xRot -= ROTATION_STEP;
        positionXw1 -= MOVE_STEP;
        positionXw2 -= MOVE_STEP;
    }

    if (key == GLUT_KEY_RIGHT)
    {
        xRot += ROTATION_STEP;
        positionXw1 += MOVE_STEP;
        positionXw2 += MOVE_STEP;
    }

    glutPostRedisplay();
}


// Draw one wheel: a triangle fan made of alternating colored segments.
void DrawWheel(GLfloat centerX, const GLfloat colorA[3], const GLfloat colorB[3])
{
    glLoadIdentity();

    // Move the wheel to its position, then rotate it around its own center.
    glTranslatef(centerX, 0.0f, 0.0f);
    glRotatef(xRot, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    for (int i = 0; i < WHEEL_SEGMENTS; ++i)
    {
        GLfloat angle0 = 2.0f * (GLfloat)M_PI * (GLfloat)i / (GLfloat)WHEEL_SEGMENTS;
        GLfloat angle1 = 2.0f * (GLfloat)M_PI * (GLfloat)(i + 1) / (GLfloat)WHEEL_SEGMENTS;

        if (i % 2 == 0)
            glColor3fv(colorA);
        else
            glColor3fv(colorB);

        // Center point
        glVertex3f(0.0f, 0.0f, 0.0f);

        // First point
        glVertex3f(WHEEL_RADIUS * cosf(angle0), WHEEL_RADIUS * sinf(angle0), 0.0f);

        // Second point
        glVertex3f(WHEEL_RADIUS * cosf(angle1), WHEEL_RADIUS * sinf(angle1), 0.0f);
    }

    glEnd();
}


// Draw two wheels
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    const GLfloat firstWheelColors[2][3] = {
        { 1.0f, 0.8f, 0.9f },   // pink
        { 0.7f, 0.5f, 1.0f }    // purple
    };

    const GLfloat secondWheelColors[2][3] = {
        { 1.0f, 0.0f, 0.0f },   // red
        { 0.0f, 1.0f, 0.0f }    // green
    };

    DrawWheel(positionXw1, firstWheelColors[0], firstWheelColors[1]);
    DrawWheel(positionXw2, secondWheelColors[0], secondWheelColors[1]);

    glutSwapBuffers();
}


// Set OpenGL settings
void Setup(void)
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}


// Adjust the view when the window size changes
void ChangeSize(GLsizei w, GLsizei h)
{
    demo::Reshape(w, h, 200, -1.0f, 1.0f);
}


int main(int argc, char* argv[])
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

    glutCreateWindow("Two Rotating Wheels");

    Setup();

    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);

    glutSpecialFunc(SpecialKeys);

    glutMainLoop();

    return 0;
}
