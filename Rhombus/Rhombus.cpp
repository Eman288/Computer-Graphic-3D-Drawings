
#include <GL/glut.h>
#include <math.h>

// Rotation angle in degrees. It keeps growing: glRotatef wraps it
// internally, so the shape spins continuously in one direction.
GLfloat rotationY = 0.0f;

// Rotation speed in degrees per second.
const GLfloat SPEED_Y = 45.0f;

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

    rotationY = fmodf(rotationY + SPEED_Y * dt, 360.0f);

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
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);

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
        TriangleNormal(top, p0, p1);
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
        TriangleNormal(bottom, p1, p0);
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
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // One positional light in eye space; the per-face normals make the
    // pyramids shade differently while the shape rotates.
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

    // Adjust the viewing area based on window dimensions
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
