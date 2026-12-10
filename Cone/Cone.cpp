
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


// Flat normal of the triangle (a, b, c), normalised, sent to glNormal3f.
// With GL_CULL_FACE the vertices must be listed counter-clockwise as seen
// from the outside, otherwise the face is discarded.
static void TriangleNormal(const GLfloat a[3], const GLfloat b[3], const GLfloat c[3])
{
    GLfloat u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    GLfloat v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
    GLfloat n[3] = { u[1] * v[2] - u[2] * v[1],
                     u[2] * v[0] - u[0] * v[2],
                     u[0] * v[1] - u[1] * v[0] };
    GLfloat len = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);

    if (len > 0.0f)
    {
        n[0] /= len;
        n[1] /= len;
        n[2] /= len;
    }

    glNormal3f(n[0], n[1], n[2]);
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

    const GLfloat PI = 3.14159f;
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
        TriangleNormal(apex, p0, p1);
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
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // One positional light in eye space; the per-face normals give every
    // segment and the base a different shade while the cone rotates.
    GLfloat lightPos[] = { 100.0f, 150.0f, 200.0f, 1.0f };
    GLfloat ambient[] = { 0.35f, 0.35f, 0.35f, 1.0f };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glShadeModel(GL_FLAT);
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
