#include "mat.h"
#include "point.h"
#include "bitmap_image.hpp"
#include <bits/stdc++.h>
using namespace std;

double pi = 2 * acos(0.0);

static unsigned long int g_seed = 1;
point eye, l, r, u;
double fovY, aspectRatio, near, far;
int screen_width, screen_height;
bitmap_image image;
stack<matrix> matrix_stack;
matrix current_matrix(4, 4);

ofstream stage1, stage2, stage3, z_buffer;
ifstream infile, config_file;

double right_limit = 1, left_limit = -1, top_limit = 1, bottom_limit = -1, front_limit = -1, back_limit = 1;
double dx, dy, topY, bottomY, leftX, rightX;
double z_max = 2, z_min = -2, z_front = -1, z_rear = 1;

inline int random()
{
    g_seed = (214013 * g_seed + 2531011);
    return (g_seed >> 16) & 0x7FFF;
}

struct Color
{
public:
    int r, g, b;
    Color(int r = 0, int g = 0, int b = 0) : r(r), g(g), b(b) {}
};

double **zBuffer;
Color **frameBuffer;
struct Triangle
{

    point vertex[3];
    Color color;
    Triangle()
    {
        color.r = random() % 256;
        color.g = random() % 256;
        color.b = random() % 256;
    }
};

vector<Triangle> triangles;

void read_input(string input_file, string config_name)
{
    infile.open(input_file);
    config_file.open(config_name);

    point look, up;
    infile >> eye.x >> eye.y >> eye.z;
    infile >> look.x >> look.y >> look.z;
    infile >> up.x >> up.y >> up.z;
    infile >> fovY >> aspectRatio >> near >> far;

    // config file data will be read here

    l = (look - eye).normalize();
    r = (l.cross(up)).normalize();
    u = (r.cross(l)).normalize();

    config_file >> screen_width >> screen_height;
    config_file >> left_limit;
    config_file >> bottom_limit;
    config_file >> z_front >> z_rear;

    stage1.open("stage1.txt");
    stage2.open("stage2.txt");
    stage3.open("stage3.txt");
    z_buffer.open("z_buffer.txt");
}

void translate(double tx, double ty, double tz)
{
    matrix result(4, 4);
    result.mat[0][3] = tx;
    result.mat[1][3] = ty;
    result.mat[2][3] = tz;

    current_matrix = current_matrix * result;
    matrix_stack.pop();
    matrix_stack.push(current_matrix);
}

void scale(double sx, double sy, double sz)
{
    matrix result(4, 4);
    result.mat[0][0] = sx;
    result.mat[1][1] = sy;
    result.mat[2][2] = sz;

    current_matrix = current_matrix * result;
    matrix_stack.pop();
    matrix_stack.push(current_matrix);
}

point rodrigues(point p, point a, double angle)
{
    angle = angle * (pi / 180);
    double c = cos(angle);
    double s = sin(angle);

    point result = p * c + a.cross(p) * s + a * a.dot(p) * (1 - c);
    return result;
}

void rotate(double angle, point axis)
{
    axis = axis.normalize();
    point i(1, 0, 0), j(0, 1, 0), k(0, 0, 1);

    point c1 = rodrigues(i, axis, angle);
    point c2 = rodrigues(j, axis, angle);
    point c3 = rodrigues(k, axis, angle);

    matrix result(4, 4);
    result.mat[0][0] = c1.x;
    result.mat[0][1] = c2.x;
    result.mat[0][2] = c3.x;

    result.mat[1][0] = c1.y;
    result.mat[1][1] = c2.y;
    result.mat[1][2] = c3.y;

    result.mat[2][0] = c1.z;
    result.mat[2][1] = c2.z;
    result.mat[2][2] = c3.z;

    current_matrix = current_matrix * result;
    matrix_stack.pop();
    matrix_stack.push(current_matrix);
}

void push()
{
    matrix_stack.push(current_matrix);
}

void pop()
{
    matrix_stack.pop();
    current_matrix = matrix_stack.top();
}

void model_transform()
{
    string command;
    while (infile >> command)
    {
        if (command == "triangle")
        {
            Triangle t;
            for (int i = 0; i < 3; i++)
            {
                double x, y, z;
                infile >> x >> y >> z;
                point v(x, y, z);
                matrix vect_matrix = v.toMatrix();
                vect_matrix = current_matrix * vect_matrix;
                v = v.toPoint(vect_matrix);
                v = v.homogeneous();
                t.vertex[i] = v;
            }
            triangles.push_back(t);

            for (int i = 0; i < 3; i++)
            {

                stage1 << std::fixed << std::setprecision(7) << t.vertex[i].x << " " << t.vertex[i].y << " " << t.vertex[i].z << endl;
            }
            stage1 << endl;
        }
        else if (command == "translate")
        {
            double tx, ty, tz;
            infile >> tx >> ty >> tz;
            translate(tx, ty, tz);
        }
        else if (command == "scale")
        {
            double sx, sy, sz;
            infile >> sx >> sy >> sz;
            scale(sx, sy, sz);
        }
        else if (command == "rotate")
        {
            double angle, x, y, z;
            infile >> angle >> x >> y >> z;
            point axis(x, y, z);
            rotate(angle, axis);
        }
        else if (command == "push")
        {
            push();
        }
        else if (command == "pop")
        {
            pop();
        }
    }
    // stage1.close();
}

void view_transform()
{
    matrix T(4, 4);
    T.mat[0][3] = -eye.x;
    T.mat[1][3] = -eye.y;
    T.mat[2][3] = -eye.z;

    matrix R(4, 4);
    R.mat[0][0] = r.x;
    R.mat[0][1] = r.y;
    R.mat[0][2] = r.z;

    R.mat[1][0] = u.x;
    R.mat[1][1] = u.y;
    R.mat[1][2] = u.z;

    R.mat[2][0] = -l.x;
    R.mat[2][1] = -l.y;
    R.mat[2][2] = -l.z;

    matrix V = R * T;

    for (int i = 0; i < triangles.size(); i++)
    {
        for (int j = 0; j < 3; j++)
        {
            matrix vect_matrix = triangles[i].vertex[j].toMatrix();
            vect_matrix = V * vect_matrix;
            triangles[i].vertex[j] = triangles[i].vertex[j].toPoint(vect_matrix);
            triangles[i].vertex[j] = triangles[i].vertex[j].homogeneous();

            stage2 << std::fixed << std::setprecision(7) << triangles[i].vertex[j].x << " " << triangles[i].vertex[j].y << " " << triangles[i].vertex[j].z << endl;
        }
        stage2 << endl;
    }
    // stage2.close();
}

void projection_transform()
{
    double fovX = fovY * aspectRatio;
    double t = near * tan((fovY / 2.0) * (pi / 180));
    double r = near * tan((fovX / 2.0) * (pi / 180));

    matrix P(4, 4, 0);
    P.mat[0][0] = near / r;
    P.mat[1][1] = near / t;
    P.mat[2][2] = -(far + near) / (far - near);
    P.mat[2][3] = -(2 * far * near) / (far - near);
    P.mat[3][2] = -1;

    for (int i = 0; i < triangles.size(); i++)
    {
        for (int j = 0; j < 3; j++)
        {
            matrix vect_matrix = triangles[i].vertex[j].toMatrix();
            vect_matrix = P * vect_matrix;
            triangles[i].vertex[j] = triangles[i].vertex[j].toPoint(vect_matrix);
            triangles[i].vertex[j] = triangles[i].vertex[j].homogeneous();

            stage3 << std::fixed << std::setprecision(7) << triangles[i].vertex[j].x << " " << triangles[i].vertex[j].y << " " << triangles[i].vertex[j].z << endl;
        }
        stage3 << endl;
    }
    // stage3.close();
}

void clip_scan(Triangle t)
{
    // three points here t.vertex[0], t.vertex[1], t.vertex[2]
    point a = t.vertex[0];
    point b = t.vertex[1];
    point c = t.vertex[2];
    double maxY = max(a.y, max(b.y, c.y));
    double minY = min(a.y, min(b.y, c.y));
    int topScanline = (int)((topY - min(topY, maxY)) / dy);
    int bottomScanline = screen_height - (int)((max(bottomY, minY) - bottomY) / dy);
    for (int i = topScanline; i <= bottomScanline; i++)
    {
        double yp = topY - i * dy;
        double xa, xb, za, zb;

        int cont = 0;
        if (yp > min(a.y, b.y) && yp < max(a.y, b.y))
        {
            za = a.z + (yp - a.y) * (b.z - a.z) / (b.y - a.y);
            xa = a.x + (yp - a.y) * (b.x - a.x) / (b.y - a.y);
            if (yp > min(a.y, c.y) && yp < max(a.y, c.y))
            {
                zb = a.z + (yp - a.y) * (c.z - a.z) / (c.y - a.y);
                xb = a.x + (yp - a.y) * (c.x - a.x) / (c.y - a.y);
            }
            else if (yp > min(b.y, c.y) && yp < max(b.y, c.y))
            {
                zb = b.z + (yp - b.y) * (c.z - b.z) / (c.y - b.y);
                xb = b.x + (yp - b.y) * (c.x - b.x) / (c.y - b.y);
            }
            else
            {
                cont = 1;
            }
        }
        else if (yp > min(a.y, c.y) && yp < max(a.y, c.y))
        {
            zb = a.z + (yp - a.y) * (c.z - a.z) / (c.y - a.y);
            xb = a.x + (yp - a.y) * (c.x - a.x) / (c.y - a.y);
            if (yp > min(b.y, c.y) && yp < max(b.y, c.y))
            {
                za = b.z + (yp - b.y) * (c.z - b.z) / (c.y - b.y);
                xa = b.x + (yp - b.y) * (c.x - b.x) / (c.y - b.y);
            }
            else if (yp > min(a.y, b.y) && yp < max(a.y, b.y))
            {
                za = a.z + (yp - a.y) * (b.z - a.z) / (b.y - a.y);
                xa = a.x + (yp - a.y) * (b.x - a.x) / (b.y - a.y);
            }
            else
            {
                cont = 1;
            }
        }
        else
        {
            continue;
        }
        if (cont == 1)
        {
            continue;
        }

        if (xa > xb)
        {
            swap(xa, xb);
            swap(za, zb);
        }

        int left_intersecting_column = (int)((max(xa, leftX) - leftX) / dx);
        int right_intersecting_column = screen_width - (int)((rightX - min(xb, rightX)) / dx);

        for (int j = left_intersecting_column; j <= right_intersecting_column; j++)
        {
            double xp = leftX + j * dx;
            double zp = za + (xp - xa) * (zb - za) / (xb - xa);
            if (zp >= z_front && zp < z_rear && zBuffer[i][j] - zp > 0.00000000001)

            {
                zBuffer[i][j] = zp;
                frameBuffer[i][j] = t.color; /// it is assigned at the time of input reading
            }
        }
    }
}
void initializeZBuffer()
{
    right_limit = -1 * left_limit;
    top_limit = -1 * bottom_limit;

    dx = (right_limit - left_limit) * 1.0 / screen_width;
    dy = (top_limit - bottom_limit) * 1.0 / screen_height;

    topY = top_limit - dy / 2.0;
    bottomY = bottom_limit + dy / 2.0;
    leftX = left_limit + dx / 2.0;
    rightX = right_limit - dx / 2.0;

    zBuffer = new double *[screen_width];
    frameBuffer = new Color *[screen_width];
    for (int i = 0; i < screen_width; i++)
    {
        zBuffer[i] = new double[screen_height];
        frameBuffer[i] = new Color[screen_height];
    }
    for (int i = 0; i < screen_width; i++)
    {
        for (int j = 0; j < screen_height; j++)
        {
            zBuffer[i][j] = z_max;
            frameBuffer[i][j] = Color();
        }
    }
    image.setwidth_height(screen_width, screen_height);
    image.set_all_channels(0, 0, 0);
}

void zBufferOutput()
{
    for (int i = 0; i < triangles.size(); i++)
    {
        clip_scan(triangles[i]);
    }

    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
        {
            if (zBuffer[i][j] < z_max)
            {
                z_buffer << std::fixed << std::setprecision(6) << zBuffer[i][j] << "\t";
            }
        }
        z_buffer << endl;
    }
    z_buffer.close();

    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
        {
            image.set_pixel(j, i, frameBuffer[i][j].r, frameBuffer[i][j].g, frameBuffer[i][j].b);
        }
    }

    image.save_image("output.bmp");
}
void freeMemory()
{
    for (int i = 0; i < screen_width; i++)
    {
        delete[] zBuffer[i];
        delete[] frameBuffer[i];
    }
    delete[] zBuffer;
    delete[] frameBuffer;
}
int main()
{
    string in_name = "scene.txt";
    string config_name = "config.txt";

    matrix_stack.push(current_matrix);

    read_input(in_name, config_name);
    model_transform();
    view_transform();
    projection_transform();
    initializeZBuffer();
    zBufferOutput();
    freeMemory();
    cout << "Done\n";
}