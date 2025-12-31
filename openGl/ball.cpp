/**
 * OpenGL 3D Drawing Demo
 *
 * This program demonstrates basic 3D rendering with OpenGL and GLUT including:
 * - Camera positioning with gluLookAt
 * - Drawing 3D shapes (cube and pyramid)
 * - Keyboard navigation for camera control
 * - Perspective projection
 * - Object toggling
 */

// --- Includes ---
// Standard Headers
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cstdlib> // rand, srand
#include <ctime>   // time

// OpenGL / GLUT Headers
#ifdef __APPLE__
#include <GLUT/glut.h> // Use GLUT framework on macOS
#else
#include <GL/glut.h> // Use standard GLUT location on Linux/Windows
#endif

#include "helper.cpp" // Custom header for point and camera classes
int PLANE_NUM = 5;

/**
 * Initialize OpenGL settings
 * Sets up background color and enables depth testing
 */

// --- Global Variables ---
// Camera position and orientation
Camera camera(point(0, 0, 4), point(0, 0, -4), point(0, 1, 0));

float camX = 0, camY = 0, camZ = 4; // Camera position
float refX = 0, refY = 0, refZ = 0; // Reference point
float upX = 0, upY = 1, upZ = 0;    // Up vector

bool rotation = false;
bool axis = true;
int animationSpeed = 30;

float angle = 0;
float initangle = 0;

double rotate = 0;

double rotate2 = 0;
// GLfloat eyex = 20, eyey = 18, eyez = 15;       // Camera position coordinates
// GLfloat centerx = 1, centery = 1, centerz = 1; // Look-at point coordinates
// GLfloat upx = 0, upy = 0, upz = 1;             // Up vector coordinates

plane planes[] = {
    // left-right
    plane({-10, 0, 10}, {-10, 10, 10}, {10, 10, 10}, {10, 0, 10}),
    plane({10, 0, 10}, {10, 10, 10}, {10, 10, -10}, {10, 0, -10}),
    // front-back
    plane({10, 0, -10}, {10, 10, -10}, {-10, 10, -10}, {-10, 0, -10}),
    plane({-10, 0, -10}, {-10, 10, -10}, {-10, 10, 10}, {-10, 0, 10}),
    plane({-10, 10, 10}, {10, 10, 10}, {10, 10, -10}, {-10, 10, -10}),
};
// --- Function Declarations ---
void initGL();
void display();
void reshapeListener(GLsizei width, GLsizei height);
void keyboardListener(unsigned char key, int x, int y);
void specialKeyListener(int key, int x, int y);
void drawAxes();
void drawCube();
void drawPyramid();
// --- chess board ---
void drawChessBoard(int width, int height, int squares)
{
    double x, y;

    x = width / squares;
    y = height / squares;

    for (int i = 0; i < squares; i++)
    {
        for (int j = 0; j < squares; j++)
        {
            if ((i + j) % 2 == 0)
                glColor3f(0, 0, 0);
            else
                glColor3f(1, 1, 1);

            glBegin(GL_QUADS);
            {
                glVertex3f(-width / 2 + i * x, 0, -height / 2 + j * y);
                glVertex3f(-width / 2 + i * x + x, 0, -height / 2 + j * y);
                glVertex3f(-width / 2 + i * x + x, 0, -height / 2 + j * y + y);
                glVertex3f(-width / 2 + i * x, 0, -height / 2 + j * y + y);
            }
            glEnd();
        }
    }
}

//---sphere---

// here the slice is for how many segment throuthout the perimeter(vertical cut)
// and the stack is useful for downside from its terminal point(horizontal cut)

point ballPosition = {0, 0.5, 0};
double ballRadius = 0.5;
double ballAngle = 90;
bool arrow = false;
double ballSpeed = 2;
point velocity_vector = {0.5, 1, 0.8};
bool simulation_on = false;
bool reset = true;
// ballup vector is the direction of the ball

//

void drawBall(double radius, int slices, int stacks)
{
    glPushMatrix();
    glTranslated(ballPosition.x, ballPosition.y, ballPosition.z);
    point temp = {velocity_vector.x, 0, velocity_vector.z};

    point rotation_axis = temp * (point{0, 1, 0});

    glRotated(-ballAngle, rotation_axis.x, rotation_axis.y, rotation_axis.z);

    struct point points[100][100];
    int i, j;
    double h, r;

    for (int i = 0; i < stacks + 1; i++)
    {
        h = radius * sin(((double)i / (double)stacks) * (pi / 2));
        r = radius * cos(((double)i / (double)stacks) * (pi / 2)); //
        for (int j = 0; j < slices + 1; j++)
        {
            points[i][j].x = r * cos(((double)j / (double)slices) * 2 * pi);
            points[i][j].y = r * sin(((double)j / (double)slices) * 2 * pi);
            points[i][j].z = h;
        }
    }

    for (i = 0; i < stacks; i++)
    {
        for (j = 0; j < slices; j++)
        {
            glBegin(GL_QUADS);
            {
                if (j % 2 == 0)
                    glColor3f(1, 0, 0);
                else
                    glColor3f(0, 1, 0);

                glVertex3f(points[i][j].x, points[i][j].y, points[i][j].z);
                glVertex3f(points[i][j + 1].x, points[i][j + 1].y, points[i][j + 1].z);
                glVertex3f(points[i + 1][j + 1].x, points[i + 1][j + 1].y, points[i + 1][j + 1].z);
                glVertex3f(points[i + 1][j].x, points[i + 1][j].y, points[i + 1][j].z);

                if (j % 2 != 0)
                    glColor3f(1, 0, 0);
                else
                    glColor3f(0, 1, 0);

                glVertex3f(points[i][j].x, points[i][j].y, -points[i][j].z);
                glVertex3f(points[i][j + 1].x, points[i][j + 1].y, -points[i][j + 1].z);
                glVertex3f(points[i + 1][j + 1].x, points[i + 1][j + 1].y, -points[i + 1][j + 1].z);
                glVertex3f(points[i + 1][j].x, points[i + 1][j].y, -points[i + 1][j].z);
            }
            glEnd();
        }
    }

    glPopMatrix();
}

// --- arrow ---
void drawArrow()
{

    point direction = velocity_vector;
    direction.normalize();
    point arrowEnd = ballPosition + direction;
    glPushMatrix();
    {
        glColor3f(1, 1, 0); // Red color for the arrow shaft
        glBegin(GL_LINES);
        {
            glVertex3f(ballPosition.x, ballPosition.y, ballPosition.z);
            glVertex3f(arrowEnd.x, arrowEnd.y, arrowEnd.z);
        }
        glLineWidth(2.0f);
        glEnd();
    }
    glPopMatrix();

    glPushMatrix();
    {
        glColor3f(1, 0, 0); // Yellow color for the arrow
        glTranslatef(arrowEnd.x, arrowEnd.y, arrowEnd.z);

        // Align cone with velocity vector
        point up(0, 0, 1);
        point rotationAxis = up * (direction);
        float angle = acos(up.x * direction.x + up.y * direction.y + up.z * direction.z) * 180.0f / M_PI;

        if (rotationAxis.length() > 0.001)
        {
            glRotatef(angle, rotationAxis.x, rotationAxis.y, rotationAxis.z);
        }

        glutSolidCone(0.06, 0.3, 10, 10);
    }
    glPopMatrix();
}

void initGL()
{

    velocity_vector.normalize();
    velocity_vector = velocity_vector * ballSpeed;
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black background
    glEnable(GL_DEPTH_TEST);              // Enable depth testing for z-culling

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();
    gluPerspective(20, 1, 1, 1000.0);
}

/**
 * Main display function
 * Sets up the camera and renders visible objects
 */
// void display()
// {
//     // clear the display
//     glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//     glClearColor(0, 0, 0, 0); // color black
//     glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

//     // Set up the model-view matrix
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();

//     // Position camera using the eye, center and up vectors
//     gluLookAt(camera.eye.x, camera.eye.y, camera.eye.z,                                                 // Camera position
//               camera.eye.x + camera.look.x, camera.eye.y + camera.look.y, camera.eye.z + camera.look.z, // Look-at point
//               camera.up.x, camera.up.y, camera.up.z);                                                   // Up vector

//     glMatrixMode(GL_MODELVIEW);
//     drawAxes();

//     drawBall(ballRadius, 10, 50);
//     if (arrow)
//         drawArrow();

//     drawChessBoard(20, 20, 20);

//     for (int i = 0; i < 5; i++)
//     {
//         if (i == 0)
//             glColor3f(0.0f, 0.8f, 0.8f);
//         else if (i == 1)
//             glColor3f(0.0f, 0.9f, 0.0f);
//         else if (i == 2)
//             glColor3f(0.8f, 0.8f, 0.0f);
//         else if (i == 3)
//             glColor3f(0.8f, 0.0f, 0.0f);
//         else
//             glColor3f(0.5f, 0.0f, 0.5f);
//         planes[i].draw();
//     }
//     glutSwapBuffers();
// }

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, refX, refY, refZ, upX, upY, upZ);

    // A1();

    // b1();

    // circle_in_circle();
    // sine_wave();

    drawAxes();

    glutSwapBuffers();
}

/**
 * Window reshape callback
 * Handles window resizing and maintains aspect ratio
 */
void reshapeListener(GLsizei width, GLsizei height)
{
    // Prevent division by zero
    if (height == 0)
        height = 1;

    // Calculate aspect ratio
    GLfloat aspect = (GLfloat)width / (GLfloat)height;

    // Set viewport to cover entire window
    glViewport(0, 0, width, height);

    // Set up perspective projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // 45-degree field of view, aspect ratio, near and far clipping planes
    gluPerspective(90, aspect, 0.1f, 100.0f);
}

/**
 * Keyboard input handler for standard keys
 * Manages camera position, object visibility, and program exit
 */

// funtional rotation according to offline specification
void keyboardListener(unsigned char key, int x, int y)
{

    switch (key)
    {
    // --- Camera Position Controls (eye coordinates) ---
    case '1':
        camera.look_left();
        printf("left rotate\n");
        break; // Move eye right
    case '2':
        camera.look_right();
        printf("right rotate\n");
        break; // Move eye left // eta tho re always barbe or kombe kintu abr ager jai gai back korbe na
    case '3':
        camera.look_up();
        printf("up rotate\n");
        break; // Move eye up
    case '4':
        camera.look_down();
        printf("down rotate\n");
        break; // Move eye down
    case '5':
        camera.tilt_clockwise();
        printf("clockwise rotate\n");
        break; // Move eye forward
    case '6':
        camera.tilt_anticlockwise();
        printf("anticlockwise rotate\n");
        break; // Move eye backward

    case 'w':
        camera.moveUp_withoutChanging_Reference();
        printf("up without reference\n");
        break; // Move look-at point left
    case 's':
        camera.moveDown_withoutChanging_Reference();
        printf("down without reference\n");
        break; // Move look-at point u
    case '+':
        if (!simulation_on && reset)
        {

            ballSpeed += 1;
            velocity_vector.normalize();
            velocity_vector = velocity_vector * ballSpeed;
            printf("ballSpeed is increased to: %lf\n", ballSpeed);
        }
        break;
    case 'r':
        if (!simulation_on)
        {

            ballPosition.x = -10.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 20.0f));
            ballPosition.z = -10.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 20.0f));
            ballPosition.y = 0.5;

            velocity_vector.x = -1.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 2.0f));
            velocity_vector.y = 0.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.5f));
            velocity_vector.z = -1.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 2.0f));
            velocity_vector.normalize();
            ballSpeed = 5;
            velocity_vector = velocity_vector * ballSpeed;
            reset = true;
            ballAngle = 90;
            printf("ballPosition is changed to: %lf %lf %lf\n", ballPosition.x, ballPosition.y, ballPosition.z);
        }
        break;

    case '-':
        if (!simulation_on && reset && ballSpeed > 5)
        {
            ballSpeed -= 1;
            velocity_vector.normalize();
            velocity_vector = velocity_vector * ballSpeed;
            printf("ballSpeed is decreased to: %lf\n", ballSpeed);
        }
        break;

    // ball simualation
    case 'v':
        arrow = !arrow;
        printf("arrow is toggled to: %d\n", arrow);
        break;

    case ' ':

        simulation_on = !simulation_on;
        if (simulation_on)
            reset = false;
        printf("simulation is toggled to: %d\n", simulation_on);

        break;

    // --- Program Control ---
    case 27:
        exit(0);
        break; // ESC key: exit program

    default:
        break; // Ignore other keys
    }

    glutPostRedisplay(); // Request a screen refresh
}

/**
 * Special key input handler (arrow keys, function keys)
 * Provides camera orbit functionality
 */

// functional translation according to offline specification
void specialKeyListener(int key, int x, int y)
{
    // double v = 0.25; // Movement increment

    // // Calculate view direction vector
    // double lx = centerx - eyex;
    // double lz = centerz - eyez;
    // double s;

    switch (key)
    {
    case GLUT_KEY_LEFT:
        // Orbit camera left around the look-at point
        camera.move_left();
        printf("left translate\n");
        break;

    case GLUT_KEY_RIGHT:
        // Orbit camera right around the look-at point
        camera.move_right();
        printf("right translate\n");
        break;

    case GLUT_KEY_UP:
        // Move camera up
        camera.move_forward();
        printf("forwawrd translate\n");
        break;

    case GLUT_KEY_DOWN:
        // Move camera down
        camera.move_backward();
        printf("backward translate\n");
        break;
    case GLUT_KEY_PAGE_UP:
        // Move camera forward
        camera.move_up();
        printf("up translate\n");
        break;

    case GLUT_KEY_PAGE_DOWN:
        // Move camera backward
        camera.move_down();
        printf("down translate\n");
        break;

    default:
        break;
    }

    glutPostRedisplay(); // Request a screen refresh
}
float old_t = 0.0f;
void animate()
{
    float t = glutGet(GLUT_ELAPSED_TIME);
    float dt = (t - old_t) / 1000.0;
    if (dt > 0.05)
        dt = 0.05; // Optional: prevent tunneling
    old_t = t;
    if (simulation_on)
    {
        if (ballPosition.y > 0)
        {

            velocity_vector.y -= 4.9 * dt;
        }

        ballPosition = ballPosition + velocity_vector * dt;
        point dis = velocity_vector * dt;
        float distance_moved = sqrt(dis.x * dis.x + dis.y * dis.y + dis.z * dis.z);
        float angle_change = (distance_moved / 0.5) * (180.0f / 3.1416f);
        ballAngle += angle_change;
        printf("ballPositionition: %lf %lf %lf\n", ballPosition.x, ballPosition.y, ballPosition.z);
        // if (ballPosition.x > 10 || ballPosition.z < 10 || ballPosition.z < -10 || ballPosition.x < -10)
        //     velocity_vector = velocity_vector * -1;
        float limit_x = 10 - ballRadius;
        float limit_z = 10 - ballRadius;
        float limit_y = 0.5;

        if (velocity_vector.length() < 0.1)
        {
            simulation_on = false;
        }

        if (ballPosition.x >= limit_x)
        {
            velocity_vector = velocity_vector - point{-1, 0, 0} * (velocity_vector.dot(point{-1, 0, 0})) * 2;

            ballPosition.x = limit_x;
        }
        else if (ballPosition.x <= -1 * limit_x)
        {
            velocity_vector = velocity_vector - point{1, 0, 0} * (velocity_vector.dot(point{1, 0, 0})) * 2;

            ballPosition.x = -1 * limit_x;
        }

        else if (ballPosition.z >= limit_z)
        {
            velocity_vector = velocity_vector - point{0, 0, -1} * (velocity_vector.dot(point{0, 0, -1})) * 2;

            ballPosition.z = limit_z;
        }

        else if (ballPosition.z <= -1 * limit_z)
        {
            velocity_vector = velocity_vector - point{0, 0, 1} * (velocity_vector.dot(point{0, 0, 1})) * 2;

            ballPosition.z = -1 * limit_z;
        }
        else if (ballPosition.y <= limit_y)
        {
            velocity_vector = velocity_vector - point{0, 1, 0} * (velocity_vector.dot(point{0, 1, 0})) * 2;
            if (velocity_vector.y < 0)
                velocity_vector.y = 0;
            velocity_vector.y -= velocity_vector.y * 0.01;
            ballPosition.y = limit_y;
        }

        // codes for any changes in Models, Camera
        glutPostRedisplay();
    }
}
/**
 * Draw coordinate axes
 * X axis: red, Y axis: green, Z axis: blue
 */
void drawAxes()
{
    glLineWidth(3); // Set line thickness

    glBegin(GL_LINES);

    // X axis (red)
    glColor3f(1, 0, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(1, 0, 0);

    // Y axis (green)
    glColor3f(0, 1, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 1, 0);

    // Z axis (blue)
    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 1);

    glEnd();
}

/**
 * Draw a colored cube centered at the origin
 * Each face has a different color
 */
void drawCube()
{
    glBegin(GL_QUADS);

    // Top face (y = 1.0f) - Green
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(10.0f, 10.0f, -10.0f);
    glVertex3f(-10.0f, 10.0f, -10.0f);
    glVertex3f(-10.0f, 10.0f, 10.0f);
    glVertex3f(10.0f, 10.0f, 10.0f);

    // Front face  (z = 1.0f) - Red
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(10.0f, 10.0f, 10.0f);
    glVertex3f(-10.0f, 10.0f, 10.0f);
    glVertex3f(-10.0f, -10.0f, 10.0f);
    glVertex3f(10.0f, -10.0f, 10.0f);

    // Left face (x = -1.0f) - Blue
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-10.0f, 10.0f, 10.0f);
    glVertex3f(-10.0f, 10.0f, -10.0f);
    glVertex3f(-10.0f, -10.0f, -10.0f);
    glVertex3f(-10.0f, -10.0f, 10.0f);

    // Right face (x = 1.0f) - Magenta
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f(10.0f, 10.0f, -10.0f);
    glVertex3f(10.0f, 10.0f, 10.0f);
    glVertex3f(10.0f, -10.0f, 10.0f);
    glVertex3f(10.0f, -10.0f, -10.0f);

    glColor3f(10.0f, 255.0f, 30.0f);
    glVertex3f(10.0f, -10.0f, -10.0f);
    glVertex3f(10.0f, -10.0f, 10.0f);
    glVertex3f(-10.0f, -10.0f, 10.0f);
    glVertex3f(-10.0f, -10.0f, -10.0f);

    glEnd();
}

/**
 * Main function: Program entry point
 */
// int main(int argc, char **argv)
// {
//     // Initialize GLUT
//     glutInit(&argc, argv);

//     // Configure display mode and window
//     glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB);
//     glutInitWindowSize(700, 700);
//     glutInitWindowPosition(50, 50);
//     glutCreateWindow("OpenGL 3D Drawing");

//     // Initialize OpenGL settings
//     initGL();
//     glEnable(GL_DEPTH_TEST); // enable Depth Testing

//     // Register callback functions
//     glutDisplayFunc(display);
//     glutReshapeFunc(reshapeListener);
//     glutKeyboardFunc(keyboardListener);
//     glutSpecialFunc(specialKeyListener);

//     glutIdleFunc(animate); // what you want to do in the idle time (when no drawing is occuring)

//     // Enter the GLUT event loop
//     glutMainLoop();

//     return 0;
// }
void timer(int value)
{
    rotate += 1;
    if (rotate > 360)
        rotate -= 360;

    rotate2 += 5;
    if (rotate2 > 360)
        rotate2 -= 360;
    glutPostRedisplay();
    glutTimerFunc(animationSpeed, timer, 0);
}

int main(int argc, char **argv)
{
    srand(time(0));
    // init();
    initGL();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("swing");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshapeListener);
    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialKeyListener);

    glutTimerFunc(animationSpeed, timer, 0);
    glutMainLoop();
    return 0;
}

// we need to use here the sine cosine approach