#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>
#include <utility>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    std::vector<std::pair<int, int>> selectedPoints;

    bool circleCreated;

    float centerX;
    float centerY;
    float radius;

    void calculateBestFitCircle();
    void clearPoints();
};

#endif