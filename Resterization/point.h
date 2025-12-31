#include <bits/stdc++.h>
#include "mat.h"
using namespace std;

// which will act as a vector here in 3D space

class point
{
public:
    double x, y, z, w;
    point()
    {
        x = 0;
        y = 0;
        z = 0;
        w = 1;
    }
    point(double x, double y, double z, double w = 1)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
    matrix toMatrix()
    {
        matrix result(4, 1);
        result.mat[0][0] = x;
        result.mat[1][0] = y;
        result.mat[2][0] = z;
        result.mat[3][0] = w;
        return result;
    }
    point toPoint(matrix m)
    {
        if (m.row != 4 || m.col != 1)
        {
            cout << "Error: Matrix dimensions do not match to convert as point" << endl;
            return point();
        }
        point result(m.mat[0][0], m.mat[1][0], m.mat[2][0], m.mat[3][0]);
        return result;
    }
    point normalize()
    {
        double len = sqrt(x * x + y * y + z * z);
        x /= len;
        y /= len;
        z /= len;
        return *this;
    }
    point homogeneous()
    {
        if (w == 1)
            return *this;
        x /= w;
        y /= w;
        z /= w;
        w /= w;
        return *this;
    }
    point cross(const point &p)
    {
        double x_cross = y * p.z - z * p.y;
        double y_cross = z * p.x - x * p.z;
        double z_cross = x * p.y - y * p.x;
        return point(x_cross, y_cross, z_cross);
    }
    double dot(const point &p)
    {
        return x * p.x + y * p.y + z * p.z;
    }
    point operator+(const point &p) const
    {
        return point(x + p.x, y + p.y, z + p.z);
    }
    point operator-(const point &p) const
    {
        return point(x - p.x, y - p.y, z - p.z);
    }
    point operator*(double s) const
    {
        return point(s * x, s * y, s * z);
    }
    point operator/(double s) const
    {
        return point(x / s, y / s, z / s);
    }
    point operator=(const point &p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        w = p.w;
        return *this;
    }
    friend ostream &operator<<(ostream &os, const point &p)
    {
        os << "(" << p.x << ", " << p.y << ", " << p.z << ", " << p.w << ")";
        return os;
    }
};
