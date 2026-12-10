
#include <GL/glut.h>
#include <math.h>

// Rotation angles in degrees. They keep growing: glRotatef wraps them
// internally, so the scene spins continuously in one direction.
GLfloat rotationX = 0.0f;
GLfloat rotationY = 0.0f;

// Rotation speed in degrees per second.
const GLfloat SPEED_X = 45.0f;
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

    rotationX = fmodf(rotationX + SPEED_X * dt, 360.0f);
    rotationY = fmodf(rotationY + SPEED_Y * dt, 360.0f);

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
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);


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
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // One positional light in eye space: with the per-face normals above
    // every side of the cube is shaded differently while it rotates.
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
