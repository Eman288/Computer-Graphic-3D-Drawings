
#include <GL/glut.h>

// Rotation speed and direction
GLfloat stepX = 0.5f;
GLfloat stepY = 0.5f;

// Rotation angles
GLfloat rotationX = 0.0f;
GLfloat rotationY = 0.0f;

GLsizei Range = 100;


// Update rotation every 10 milliseconds
void TimerFunction(int value)
{
    // Change rotation angles
    rotationX += stepX;
    rotationY += stepY;

    // Reverse X direction at the limits
    if (rotationX >= 360)
        stepX = -0.5f;
    else if (rotationX <= 0)
        stepX = 0.5f;

    // Reverse Y direction at the limits
    if (rotationY >= 360)
        stepY = -0.5f;
    else if (rotationY <= 0)
        stepY = 0.5f;

    // Request a new frame
    glutPostRedisplay();

    // Call TimerFunction again after 10 milliseconds
    glutTimerFunc(10, TimerFunction, 1);
}


// Draw the cube
// note: if you want a specific color, get that color in rgb then divide it by 255 
void RenderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Rotate around X and Y axes
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);


    glBegin(GL_QUADS);

    // Front face - Red
    glColor3f(1.0f, 0.0f, 0.0f);

    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(-50.0, 0.0, 0.0);
    glVertex3f(-50.0, 50.0, 0.0);
    glVertex3f(0.0, 50.0, 0.0);


    // Back face - Blue
    glColor3f(0.0f, 0.0f, 1.0f);

    glVertex3f(0.0, 0.0, 50.0);
    glVertex3f(-50.0, 0.0, 50.0);
    glVertex3f(-50.0, 50.0, 50.0);
    glVertex3f(0.0, 50.0, 50.0);


    // Top face - Yellow
    glColor3f(1.0f, 1.0f, 0.0f);

    glVertex3f(0.0, 50.0, 50.0);
    glVertex3f(-50.0, 50.0, 50.0);
    glVertex3f(-50.0, 50.0, 0.0);
    glVertex3f(0.0, 50.0, 0.0);


    // Bottom face - Cyan
    glColor3f(0.0f, 1.0f, 1.0f);

    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(-50.0, 0.0, 0.0);
    glVertex3f(-50.0, 0.0, 50.0);
    glVertex3f(0.0, 0.0, 50.0);


    // Left face - Purple
    glColor3f(0.8f, 0.4f, 1.0f);

    glVertex3f(-50.0, 0.0, 0.0);
    glVertex3f(-50.0, 0.0, 50.0);
    glVertex3f(-50.0, 50.0, 50.0);
    glVertex3f(-50.0, 50.0, 0.0);


    // Right face - Pink 
    glColor3f(1.0f, 0.7529f, 0.796078f);

    glVertex3f(0.0, 0.0, 0.0);
    glVertex3f(0.0, 0.0, 50.0);
    glVertex3f(0.0, 50.0, 50.0);
    glVertex3f(0.0, 50.0, 0.0);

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
    glutTimerFunc(30, TimerFunction, 1);

    glutMainLoop();

    return 0;
}
