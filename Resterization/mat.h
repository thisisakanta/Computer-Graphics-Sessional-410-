#ifndef MAT_H
#define MAT_H

#include <bits/stdc++.h>
using namespace std;

class matrix
{
public:
    int row, col;
    double **mat;

    matrix(int r, int c, bool identity = 1)
    {
        row = r;
        col = c;
        mat = new double *[row];
        for (int i = 0; i < row; i++)
        {
            mat[i] = new double[col];
            for (int j = 0; j < col; j++)
            {
                if (identity && i == j)
                    mat[i][j] = 1.0;
                else
                    mat[i][j] = 0.0;
            }
        }
    }
    matrix(const matrix &m)
    {
        row = m.row;
        col = m.col;
        mat = new double *[row];
        for (int i = 0; i < row; i++)
        {
            mat[i] = new double[col];
            for (int j = 0; j < col; j++)
            {
                mat[i][j] = m.mat[i][j];
            }
        }
    }
    ~matrix()
    {
        for (int i = 0; i < row; i++)
        {
            delete[] mat[i];
        }
        delete[] mat;
    }
    matrix operator+(const matrix &m) const
    {
        matrix result(row, col);
        if (row != m.row || col != m.col)
        {
            cout << "Error: Matrix dimensions do not match for addition" << endl;
            return result;
        }

        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
                result.mat[i][j] = mat[i][j] + m.mat[i][j];
        }

        return result;
    }
    matrix operator-(const matrix &m) const
    {
        matrix result(row, col);
        if (row != m.row || col != m.col)
        {
            cout << "Error: Matrix dimensions do not match for subtraction" << endl;
            return result;
        }

        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
                result.mat[i][j] = mat[i][j] - m.mat[i][j];
        }

        return result;
    }
    matrix operator*(const matrix &m) const
    {
        matrix result(row, m.col);
        if (col != m.row)
        {
            cout << "Error: Matrix dimensions do not match for multiplication" << endl;
            return result;
        }

        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < m.col; j++)
            {
                result.mat[i][j] = 0;
                for (int k = 0; k < col; k++)
                {
                    result.mat[i][j] += mat[i][k] * m.mat[k][j];
                }
            }
        }

        return result;
    }
    // scalar multiplication
    matrix operator*(double scalar) const
    {
        matrix result(row, col);
        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
                result.mat[i][j] = mat[i][j] * scalar;
        }
        return result;
    }

    matrix operator=(const matrix &m)
    {
        if (this == &m)
            return *this;

        for (int i = 0; i < row; i++)
            delete[] mat[i];
        delete[] mat;

        row = m.row;
        col = m.col;
        mat = new double *[row];
        for (int i = 0; i < row; i++)
        {
            mat[i] = new double[col];
            for (int j = 0; j < col; j++)
                mat[i][j] = m.mat[i][j];
        }

        return *this;
    }

    friend ostream &operator<<(ostream &out, const matrix &m)
    {
        for (int i = 0; i < m.row; i++)
        {
            for (int j = 0; j < m.col; j++)
                out << fixed << setprecision(7) << m.mat[i][j] << " ";
            out << endl;
        }

        return out;
    }
};

#endif