#pragma once
#ifndef _SHAPE_H_
#define _SHAPE_H_

#include "Lib.h"

using namespace std;

class Shape {
protected:
    MyColor strokeColor;
    float strokeWidth;
    MyColor fillColor;
    float xmin, ymin, xmax, ymax;  // Bounding box attributes
    string name;

public:
    Shape();
    Shape(MyColor stroke, float strokeW, MyColor fill, string shapeName);

    MyColor getStrokeColor();
    float getStrokeWidth();
    MyColor getFillColor();
    float getXmin();
    float getXmax();
    float getYmin();
    float getYmax();
    string getName();

    void setStrokeColor(MyColor strokeColor);
    void setStrokeWidth(float strokeWidth);
    void setFillColor(MyColor fillColor);
    void setXmin(float x);
    void setXmax(float x);
    void setYmin(float y);
    void setYmax(float y);
    void setName(string name);

    int nameTonum();
    virtual void calculateBoundingBox() = 0;
    virtual ~Shape() {

    }
};
#endif