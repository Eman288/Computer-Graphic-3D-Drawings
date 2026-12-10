
#include <GL/glut.h>
#include <math.h>

// Rotation angles in degrees. They keep growing: glRotatef wraps them
// internally, so the scene spins continuously in one direction.
GLfloat rotationX = 0.0f;
GLfloat rotationY = 0.0f;
GLfloat rotationZ = 0.0f;

// Rotation speed in degrees per second, one value per axis.
const GLfloat SPEED_X = 45.0f;
const GLfloat SPEED_Y = 30.0f;
const GLfloat SPEED_Z = 20.0f;

// Time of the previous tick, in milliseconds (GLUT_ELAPSED_TIME).
int lastTime = 0;

GLsizei Range = 100;


// Advance the rotation from wall-clock time, then request a new frame.
void TimerFunction(int value)
{
    int now = glutGet(GLUT_ELAPSED_TIME);

    if (lastTime == 0)
        lastTime = now;   // the first tick only establishes the time base

    GLfloat dt = (GLfloat)(now - lastTime) / 1000.0f;
    lastTime = now;

    // A stalled window (drag, resize, ...) must not fast-forward the animation.
    if (dt > 0.1f)
        dt = 0.1f;

    rotationX = fmodf(rotationX + SPEED_X * dt, 360.0f);
    rotationY = fmodf(rotationY + SPEED_Y * dt, 360.0f);
    rotationZ = fmodf(rotationZ + SPEED_Z * dt, 360.0f);

    glutPostRedisplay();

    glutTimerFunc(16, TimerFunction, 1);   // ~60 frames per second
}



// Draw the cone
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Rotate around X, Y and Z axes
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationZ, 0.0f, 0.0f, 1.0f);

    GLfloat angle;
    GLfloat x, y;
    GLfloat PI = 3.14159f;
    int color = 0;

    // Draw cone body
    for (angle = 0.0f; angle < 2 * PI; angle += PI / 8)
    {
        glBegin(GL_TRIANGLES);

        if (color % 2 == 0)
            glColor3f(1.0f, 0.75f, 0.76f);
        else
            glColor3f(0.5f, 1.0f, 0.5f);

        color += 1;
        glVertex3f(0.0f, 0.0f, 50.0f);

        x = 50.0f * cos(angle);
        y = 50.0f * sin(angle);
        glVertex3f(x, y, -50.0f);

        x = 50.0f * cos(angle + PI / 8);
        y = 50.0f * sin(angle + PI / 8);
        glVertex3f(x, y, -50.0f);

        glEnd();
    }

    // Draw circular base
    glColor3f(0.8f, 0.6f, 1.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, 0.0f, -50.0f);

    for (angle = 0.0f; angle <= 2 * PI; angle += PI / 16)
    {
        x = 50.0f * cos(angle);
        y = 50.0f * sin(angle);
        glVertex3f(x, y, -50.0f);
    }

    glEnd();

    glutSwapBuffers();
}


// Set OpenGL settings
void Setup(void)
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);
}


// Adjust the view when the window size changes
void ChangeSize(GLsizei w, GLsizei h)
{
    GLfloat nRange = (GLfloat)Range;

    if (w <= 0) w = 1;
    if (h <= 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (w <= h)
        glOrtho(-nRange, nRange,
            -nRange * (GLfloat)h / w,
            nRange * (GLfloat)h / w,
            -nRange, nRange);
    else
        glOrtho(-nRange * (GLfloat)w / h,
            nRange * (GLfloat)w / h,
            -nRange, nRange,
            -nRange, nRange);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}



int main(int argc, char* argv[])
{
    glutInit(&argc, argv);

    // Enable double buffering, RGBA colors and depth buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

    glutCreateWindow("Cube");

    Setup();

    // Register display and resize functions
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);

    // Start the animation
    glutTimerFunc(16, TimerFunction, 1);

    glutMainLoop();

    return 0;
}
