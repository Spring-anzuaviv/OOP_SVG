#pragma once
#ifndef _CIRCLE_H_
#define _CIRCLE_H_
#include "Shape.h"

using namespace std;

class circle : public Shape {
private:
    point c;
    float radius;

public:
    circle();
    circle(float centerX, float centerY, float r, MyColor stroke, float strokeW, MyColor fill, string name);

    float getCirCx();
    float getCirCy();
    float getradius();

    void setCirCx(float x);
    void setCirCy(float y);
    void setRadius(float radius);

    void calculateBoundingBox() override;
};

#endif