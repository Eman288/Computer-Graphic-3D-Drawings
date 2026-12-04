
#include <math.h>
#include <GL/glut.h>

GLfloat GL_PI = 3.14159f;
GLfloat xRot = 0.0f;

GLfloat positionXw1 = -100;
GLfloat positionXw2 = 100;




// Control rotation using arrow keys
void SpecialKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
    {
        xRot -= 5.0f;
        positionXw1 -= 5.0f;
        positionXw2-= 5.0f;
    }

    if (key == GLUT_KEY_RIGHT)
    {
        xRot += 5.0f;
        positionXw1 += 5.0;
        positionXw2 += 5.0;

    }

    glutPostRedisplay();
}


// Draw two wheels
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // First wheel
    GLfloat x, y, angle;

    glPushMatrix();

    // Move the wheel to its position
    glTranslatef(positionXw1, 0.0f, 0.0f);

    // Rotate the wheel
    glRotatef(xRot, 0.0f, 0.0f, 1.0f);

    int color1 = 0;

    glBegin(GL_TRIANGLES);

    for (angle = 0.0f; angle < 2 * GL_PI; angle += 0.1f / 0.7f)
    {
        if (color1 % 2 == 0)
            glColor3f(1.0f, 0.8f, 0.9f);
        else
            glColor3f(0.7f, 0.5f, 1.0f);

        // Center point
        glVertex3f(0.0f, 0.0f, 0.0f);

        // First point
        x = 80.0f * cos(angle);
        y = 80.0f * sin(angle);
        glVertex3f(x, y, 0.0f);

        // Second point
        x = 80.0f * cos(angle + 0.1f / 0.7f);
        y = 80.0f * sin(angle + 0.1f / 0.7f);
        glVertex3f(x, y, 0.0f);

        color1++;
    }

    glEnd();
    glLoadIdentity();


    // Second wheel

    // Move the wheel to its position
    glTranslatef(positionXw2, 0.0f, 0.0f);

    // Rotate the wheel
    glRotatef(xRot, 0.0f, 0.0f, 1.0f);

    int color2 = 0;

    glBegin(GL_TRIANGLES);

    for (angle = 0.0f; angle < 2 * GL_PI; angle += 0.1f / 0.7f)
    {
        if (color2 % 2 == 0)
            glColor3f(1.0f, 0.0f, 0.0f);
        else
            glColor3f(0.0f, 1.0f, 0.0f);

        // Center point
        glVertex3f(0.0f, 0.0f, 0.0f);

        // First point
        x = 80.0f * cos(angle);
        y = 80.0f * sin(angle);
        glVertex3f(x, y, 0.0f);

        // Second point
        x = 80.0f * cos(angle + 0.1f / 0.7f);
        y = 80.0f * sin(angle + 0.1f / 0.7f);
        glVertex3f(x, y, 0.0f);

        color2++;
    }

    glEnd();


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
    GLfloat nRange = 200.0f;

    if (w <= 0) w = 1;
    if (h <= 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (w <= h)
        glOrtho(-nRange, nRange,
            -nRange * (GLfloat)h / w,
            nRange * (GLfloat)h / w,
            -1.0, 1.0);
    else
        glOrtho(-nRange * (GLfloat)w / h,
            nRange * (GLfloat)w / h,
            -nRange, nRange,
            -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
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
