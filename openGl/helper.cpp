// OpenGL / GLUT Headers

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#ifdef __APPLE__
#include <GLUT/glut.h> // Use GLUT framework on macOS
#else
#include <GL/glut.h> // Use standard GLUT location on Linux/Windows
#endif

#define pi 3.1416
struct point
{
    double x, y, z;
    // point initialization
    point()
    {
        x = 0;
        y = 0;
        z = 0;
    }
    point(double x, double y, double z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
    point(const point &p)
    {
        this->x = p.x;
        this->y = p.y;
        this->z = p.z;
    }

    // arithmetic operations
    point operator+(point b)
    {
        return point(x + b.x, y + b.y, z + b.z);
    }
    point operator-(point b)
    {
        return point(x - b.x, y - b.y, z - b.z);
    }
    // multiply by a scalar
    point operator*(double b)
    {
        return point(x * b, y * b, z * b);
    }
    // cross product
    point operator*(point b)
    {
        return point(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    point operator/(double b)
    {
        return point(x / b, y / b, z / b);
    }

    // distance between two points
    double distance(point b)
    {
        return sqrt((x - b.x) * (x - b.x) + (y - b.y) * (y - b.y) + (z - b.z) * (z - b.z));
    }
    // distance from origin
    double length()
    {
        return sqrt(x * x + y * y + z * z);
    }
    // normalize the point
    void normalize()
    {
        *this = *this / length();
    }
    // dot product considering the point as a vector
    double dot(point b)
    {
        return x * b.x + y * b.y + z * b.z;
    }
};

// plane is necessary to get the correct point.

struct plane
{
public:
    point a, b, c, d;

    plane() {}

    plane(point a, point b, point c, point d)
    {
        this->a = a;
        this->b = b;
        this->c = c;
        this->d = d;
    }

    void draw()
    {
        // glColor3f(1, 0, 0);
        glBegin(GL_QUADS);
        {
            glVertex3f(a.x, a.y, a.z);
            glVertex3f(b.x, b.y, b.z);
            glVertex3f(c.x, c.y, c.z);
            glVertex3f(d.x, d.y, d.z);
        }
        glEnd();
    }

    // get normal vector of the plane
    point get_normal()
    {
        point ab = b - a;
        point ac = c - a;
        point normal = ab * ac;
        return normal / normal.length();
    }

    // intersection point of a line and a plane
    point get_intersection(point p, point q, double offset = 0)
    {
        point normal = get_normal();
        if (p.distance(normal) > p.distance(normal * -1.0))
            offset *= -1;
        point _a = a + normal * offset;
        double t = (normal.dot(_a) - normal.dot(p)) / normal.dot(q - p);
        return p + (q - p) * t;
    }
};

struct Camera
{

    point eye, look, up, right;
    double mov_angle, mov_speed;

    Camera(point eye, point look, point up)
    {
        this->eye = eye;
        this->look = look;
        this->up = up;
        point forward = (look - eye) * up;
        forward.normalize();
        this->right = forward * up;
        this->right.normalize();
        this->up = right * look;
        this->up.normalize();
        mov_angle = 1 * pi / 180.0;
        mov_speed = 0.1;
        printf("eye: %lf %lf %lf\n", eye.x, eye.y, eye.z);
        printf("look: %lf %lf %lf\n", look.x, look.y, look.z);
        printf("up: %lf %lf %lf\n", up.x, up.y, up.z);
        printf("right: %lf %lf %lf\n", right.x, right.y, right.z);
        printf("forward: %lf %lf %lf\n", forward.x, forward.y, forward.z);
    }

    // rotation funtion

    void axis_rotate(point &vec1, point &vec2, double mov_angle_radian)

    {

        vec1.normalize();
        vec2.normalize();
        point temp = vec1;
        vec1 = vec1 * cos(mov_angle_radian) + vec2 * sin(mov_angle_radian);
        vec2 = temp * (-sin(mov_angle_radian)) + vec2 * cos(mov_angle_radian);
    }

    void look_left()
    {
        printf("yes i am here");
        axis_rotate(look, right, -mov_angle);
    }

    void look_right()
    {
        axis_rotate(look, right, mov_angle);
    }

    void look_up()
    {
        axis_rotate(look, up, mov_angle);
    }

    void look_down()
    {
        axis_rotate(look, up, -mov_angle);
    }

    void tilt_clockwise()
    {
        axis_rotate(up, right, mov_angle);
    }

    void tilt_anticlockwise()
    {
        axis_rotate(up, right, -mov_angle);
    }
    void moveUp_withoutChanging_Reference()
    {
        point temp = eye;
        eye = eye + up * mov_speed;
        point a = temp - eye;
        point b = look - temp;
        look = a + b;
        look.normalize();
        // up = right * look;
        // up.normalize();
        // right = look * up;
        // point temp =  eye;
        // eye = eye + up * mov_speed;
        // look = temp - eye;
        // look.normalize();
        // up = right * look;
        // up.normalize();
        // right = look * up;
    }
    void moveDown_withoutChanging_Reference()
    {
        point temp = eye;
        eye = eye - up * mov_speed;
        point a = temp - eye;
        point b = look - temp;
        look = a + b;
        look.normalize();
        // up = right * look;
        // up.normalize();
        // right = look * up;
    }

    // translation functions
    void move_forward()
    {
        eye = eye + look * mov_speed;
    }
    void move_backward()
    {
        eye = eye - look * mov_speed;
    }
    void move_left()
    {
        eye = eye - right * mov_speed;
    }
    void move_right()
    {
        eye = eye + right * mov_speed;
    }
    void move_up()
    {
        eye = eye + up * mov_speed;
    }
    void move_down()
    {
        eye = eye - up * mov_speed;
    }
};