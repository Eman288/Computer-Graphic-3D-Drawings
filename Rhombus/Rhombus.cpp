
#include <GL/glut.h>

#include "../common/gl_demo.h"

GLsizei Range = 100;

// 45 degrees per second around Y only.
demo::Spinner spinner(0.0f, 45.0f, 0.0f);


// Advance the rotation from wall-clock time, then request a new frame.
void TimerFunction(int value)
{
    spinner.Tick();

    glutPostRedisplay();

    glutTimerFunc(16, TimerFunction, 1);   // ~60 frames per second
}


// Draw the rhombus (an octahedron: a square "equator" with a pyramid on
// top and a mirrored pyramid below).
//
// The shape is centered on the origin, so glRotatef spins it in place.
// Corners are listed counter-clockwise as seen from above (+Y), which makes
// (apex, corner[i], corner[i + 1]) counter-clockwise from the outside.
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Rotate around Y axis
    spinner.Apply();

    const GLfloat corners[4][3] = {
        {  25.0f, 0.0f, -25.0f },
        { -25.0f, 0.0f, -25.0f },
        { -25.0f, 0.0f,  25.0f },
        {  25.0f, 0.0f,  25.0f }
    };

    const GLfloat top[3] = { 0.0f, 50.0f, 0.0f };
    const GLfloat bottom[3] = { 0.0f, -50.0f, 0.0f };

    const GLfloat colors[4][3] = {
        { 1.0f, 0.0f, 1.0f },   // magenta
        { 0.0f, 0.0f, 1.0f },   // blue
        { 0.0f, 1.0f, 0.0f },   // green
        { 0.3f, 0.5f, 1.0f }    // light blue
    };

    // top pyramid
    for (int i = 0; i < 4; ++i)
    {
        const GLfloat* p0 = corners[i];
        const GLfloat* p1 = corners[(i + 1) % 4];

        glColor3fv(colors[i]);

        glBegin(GL_TRIANGLES);
        demo::TriangleNormal(top, p0, p1);
        glVertex3fv(top);
        glVertex3fv(p0);
        glVertex3fv(p1);
        glEnd();
    }

    // bottom pyramid: same faces, mirrored, so the winding is reversed
    for (int i = 0; i < 4; ++i)
    {
        const GLfloat* p0 = corners[i];
        const GLfloat* p1 = corners[(i + 1) % 4];

        glColor3fv(colors[i]);

        glBegin(GL_TRIANGLES);
        demo::TriangleNormal(bottom, p1, p0);
        glVertex3fv(bottom);
        glVertex3fv(p1);
        glVertex3fv(p0);
        glEnd();
    }

    // square base, facing down so it is counter-clockwise from below
    glColor3f(0.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3fv(corners[3]);
    glVertex3fv(corners[2]);
    glVertex3fv(corners[1]);
    glVertex3fv(corners[0]);
    glEnd();

    // Display the new frame
    glutSwapBuffers();
}


// Set OpenGL settings
void Setup(void)
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    // Enable depth testing to display faces correctly
    glEnable(GL_DEPTH_TEST);

    // Discard faces pointing away from the camera (all faces are wound CCW).
    demo::EnableBackFaceCulling();

    // One positional light in eye space; the per-face normals make the
    // pyramids shade differently while the shape rotates.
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

    glutCreateWindow("Rotating 3D Rhombus (Octahedron)");

    Setup();

    // Register display and resize functions
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);

    // Start the animation
    glutTimerFunc(16, TimerFunction, 1);

    glutMainLoop();

    return 0;
}
