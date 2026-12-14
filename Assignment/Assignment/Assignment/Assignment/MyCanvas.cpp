
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

MyCanvas::MyCanvas()
    : circleCreated(false),
    centerX(0.0f),
    centerY(0.0f),
    radius(0.0f)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::clearPoints()
{
    selectedPoints.clear();

    circleCreated = false;
    centerX = 0.0f;
    centerY = 0.0f;
    radius = 0.0f;

    refresh();
}

void MyCanvas::display()
{
    clear();

    const int rows = 20;
    const int cols = 20;
    const float margin = 20.0f;

    float xStep = (_width - 2.0f * margin) / (cols - 1);
    float yStep = (_height - 2.0f * margin) / (rows - 1);

    // Draw grid points
    glPointSize(6.0f);

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            int px = static_cast<int>(margin + col * xStep + 0.5f);
            int py = static_cast<int>(margin + row * yStep + 0.5f);

            bool selected = false;

            for (const auto& point : selectedPoints)
            {
                if (point.first == px && point.second == py)
                {
                    selected = true;
                    break;
                }
            }

            if (selected)
                drawPoint(px, py, 0, 0, 255);
            else
                drawPoint(px, py, 127, 127, 127);
        }
    }

    // Draw best-fit circle
    if (circleCreated)
    {
        glLineWidth(3.0f);

        drawCircle(
            static_cast<int>(centerX),
            static_cast<int>(centerY),
            static_cast<GLuint>(radius + 0.5f),
            255, 0, 0
        );
    }

    glLineWidth(1.0f);
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    const int rows = 20;
    const int cols = 20;
    const float margin = 20.0f;

    float xStep = (_width - 2.0f * margin) / (cols - 1);
    float yStep = (_height - 2.0f * margin) / (rows - 1);

    int col = static_cast<int>(
        std::round((x - margin) / xStep)
        );

    int row = static_cast<int>(
        std::round((y - margin) / yStep)
        );

    if (row < 0 || row >= rows || col < 0 || col >= cols)
        return;

    int px = static_cast<int>(margin + col * xStep + 0.5f);
    int py = static_cast<int>(margin + row * yStep + 0.5f);

    // Toggle selected point
    auto it = std::find(
        selectedPoints.begin(),
        selectedPoints.end(),
        std::make_pair(px, py)
    );

    if (it != selectedPoints.end())
        selectedPoints.erase(it);
    else
        selectedPoints.push_back(std::make_pair(px, py));

    circleCreated = false;
    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    // Mouse movement is not required in Problem 2.
}

void MyCanvas::calculateBestFitCircle()
{
    int n = static_cast<int>(selectedPoints.size());

    if (n < 3)
    {
        std::cout << "Select at least 3 points.\n";
        return;
    }

    double sx = 0, sy = 0;
    double sxx = 0, syy = 0, sxy = 0;
    double sxxx = 0, syyy = 0;
    double sxxy = 0, sxyy = 0;

    for (const auto& point : selectedPoints)
    {
        double x = point.first;
        double y = point.second;
        double q = x * x + y * y;

        sx += x;
        sy += y;

        sxx += x * x;
        syy += y * y;
        sxy += x * y;

        sxxx += x * q;
        syyy += y * q;
        sxxy += x * x * y;
        sxyy += x * y * y;
    }

    // Normal equations for:
    // x*x + y*y + A*x + B*y + C = 0

    double mat[3][4] =
    {
        { sxx, sxy, sx, -sxxx - sxyy },
        { sxy, syy, sy, -sxxy - syyy },
        { sx,  sy,  (double)n, -sxx - syy }
    };

    // Gaussian elimination with partial pivoting
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::fabs(mat[j][i]) > std::fabs(mat[pivot][i]))
                pivot = j;
        }

        if (std::fabs(mat[pivot][i]) < 1e-10)
        {
            std::cout << "Cannot calculate circle: points are degenerate.\n";
            return;
        }

        for (int k = i; k < 4; k++)
            std::swap(mat[i][k], mat[pivot][k]);

        for (int j = i + 1; j < 3; j++)
        {
            double factor = mat[j][i] / mat[i][i];

            for (int k = i; k < 4; k++)
                mat[j][k] -= factor * mat[i][k];
        }
    }

    // Back substitution
    double sol[3] = { 0, 0, 0 };

    for (int i = 2; i >= 0; i--)
    {
        sol[i] = mat[i][3];

        for (int j = i + 1; j < 3; j++)
            sol[i] -= mat[i][j] * sol[j];

        sol[i] /= mat[i][i];
    }

    double A = sol[0];
    double B = sol[1];
    double C = sol[2];

    double cx = -A / 2.0;
    double cy = -B / 2.0;
    double rSquared = cx * cx + cy * cy - C;

    if (rSquared <= 0.0)
    {
        std::cout << "Invalid circle radius.\n";
        return;
    }

    centerX = static_cast<float>(cx);
    centerY = static_cast<float>(cy);
    radius = static_cast<float>(std::sqrt(rSquared));

    circleCreated = true;

    std::cout << "Best-fit circle calculated.\n";
    std::cout << "Center: (" << centerX << ", " << centerY << ")\n";
    std::cout << "Radius: " << radius << "\n";

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 'g' || key == 'G')
    {
        calculateBestFitCircle();
    }
    else if (key == 'c' || key == 'C')
    {
        clearPoints();
    }
    else if (key == 27)
    {
        exit(0);
    }
}
