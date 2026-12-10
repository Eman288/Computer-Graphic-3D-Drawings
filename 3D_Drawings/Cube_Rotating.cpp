
#include <GL/glut.h>

#include "../common/gl_demo.h"

GLsizei Range = 100;

// 45 degrees per second around X and Y.
demo::Spinner spinner(45.0f, 45.0f, 0.0f);


// Advance the rotation from wall-clock time, then request a new frame.
void TimerFunction(int value)
{
    spinner.Tick();

    glutPostRedisplay();

    glutTimerFunc(16, TimerFunction, 1);   // ~60 frames per second
}


// Draw the cube
// note: if you want a specific color, get that color in rgb then divide it by 255
//
// The cube is centered on the origin (a 50 unit edge spans -25..25 on every
// axis) so that glRotatef spins it in place instead of around one of its
// corners. Every face is listed counter-clockwise as seen from the outside,
// which is what GL_CULL_FACE expects.
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Rotate around X and Y axes
    spinner.Apply();


    glBegin(GL_QUADS);

    // Front face (+Z) - Red
    glNormal3f(0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 0.0f, 0.0f);

    glVertex3f(-25.0f, -25.0f, 25.0f);
    glVertex3f(25.0f, -25.0f, 25.0f);
    glVertex3f(25.0f, 25.0f, 25.0f);
    glVertex3f(-25.0f, 25.0f, 25.0f);


    // Back face (-Z) - Blue
    glNormal3f(0.0f, 0.0f, -1.0f);
    glColor3f(0.0f, 0.0f, 1.0f);

    glVertex3f(25.0f, -25.0f, -25.0f);
    glVertex3f(-25.0f, -25.0f, -25.0f);
    glVertex3f(-25.0f, 25.0f, -25.0f);
    glVertex3f(25.0f, 25.0f, -25.0f);


    // Top face (+Y) - Yellow
    glNormal3f(0.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 0.0f);

    glVertex3f(-25.0f, 25.0f, 25.0f);
    glVertex3f(25.0f, 25.0f, 25.0f);
    glVertex3f(25.0f, 25.0f, -25.0f);
    glVertex3f(-25.0f, 25.0f, -25.0f);


    // Bottom face (-Y) - Cyan
    glNormal3f(0.0f, -1.0f, 0.0f);
    glColor3f(0.0f, 1.0f, 1.0f);

    glVertex3f(-25.0f, -25.0f, -25.0f);
    glVertex3f(25.0f, -25.0f, -25.0f);
    glVertex3f(25.0f, -25.0f, 25.0f);
    glVertex3f(-25.0f, -25.0f, 25.0f);


    // Left face (-X) - Purple
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glColor3f(0.8f, 0.4f, 1.0f);

    glVertex3f(-25.0f, -25.0f, -25.0f);
    glVertex3f(-25.0f, -25.0f, 25.0f);
    glVertex3f(-25.0f, 25.0f, 25.0f);
    glVertex3f(-25.0f, 25.0f, -25.0f);


    // Right face (+X) - Pink
    glNormal3f(1.0f, 0.0f, 0.0f);
    glColor3f(1.0f, 0.7529f, 0.796078f);

    glVertex3f(25.0f, -25.0f, 25.0f);
    glVertex3f(25.0f, -25.0f, -25.0f);
    glVertex3f(25.0f, 25.0f, -25.0f);
    glVertex3f(25.0f, 25.0f, 25.0f);

    glEnd();

    // Display the new frame
    glutSwapBuffers();
}


// Set OpenGL settings
void Setup(void)
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    // Enable depth testing to display cube faces correctly
    glEnable(GL_DEPTH_TEST);

    // Skip faces that point away from the camera. The winding is CCW, so
    // this discards roughly half of the faces before they are rasterized.
    demo::EnableBackFaceCulling();

    // One positional light in eye space: with the per-face normals above
    // every side of the cube is shaded differently while it rotates.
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

    glutCreateWindow("Rotating 3D Cube");

    Setup();

    // Register display and resize functions
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);

    // Start the animation
    glutTimerFunc(16, TimerFunction, 1);

    glutMainLoop();

    return 0;
}
