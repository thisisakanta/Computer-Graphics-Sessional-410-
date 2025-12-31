#include <bits/stdc++.h>
using namespace std;

struct Vector3D
{
    Vector3D() {}
    double x, y, z;

    Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
    Vector3D(const Vector3D &p) : x(p.x), y(p.y), z(p.z) {}

    double length() { return sqrt(x * x + y * y + z * z); }
    void normalize() { *this = *this / length(); }
    Vector3D getNormalized() { return *this / length(); }
    double dot(Vector3D b) { return x * b.x + y * b.y + z * b.z; }
    double distance(Vector3D b) { return sqrt((x - b.x) * (x - b.x) + (y - b.y) * (y - b.y) + (z - b.z) * (z - b.z)); }

    Vector3D operator+(Vector3D b) { return Vector3D(x + b.x, y + b.y, z + b.z); }
    Vector3D operator-(Vector3D b) { return Vector3D(x - b.x, y - b.y, z - b.z); }
    Vector3D operator*(double b) { return Vector3D(x * b, y * b, z * b); }
    Vector3D operator/(double b) { return Vector3D(x / b, y / b, z / b); }
    Vector3D operator*(Vector3D b) { return Vector3D(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x); }
    Vector3D operator=(Vector3D b)
    {
        x = b.x, y = b.y, z = b.z;
        return *this;
    }
    friend std::istream &operator>>(std::istream &in, Vector3D &v)
    {
        in >> v.x >> v.y >> v.z;
        return in;
    }
    friend std::ostream &operator<<(std::ostream &out, Vector3D &v)
    {
        out << v.x << " " << v.y << " " << v.z;
        return out;
    }
};