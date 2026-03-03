#include "stdafx.h"
#include "Circle.h"

circle::circle() {
    c.setX(0);
    c.setY(0);
    radius = 0;
};

circle::circle(float centerX, float centerY, float r, MyColor stroke, float strokeW, MyColor fill, string name) : Shape(stroke, strokeW, fill, name), radius(r) {
    c.setX(centerX);
    c.setY(centerY);
    calculateBoundingBox();
}

float circle::getCirCx() {
    return this->c.getX();
}

float circle::getCirCy() {
    return this->c.getY();
}

float circle::getradius() {
    return this->radius;
}

void circle::setCirCx(float x) {
    this->c.setX(x);
}

void circle::setCirCy(float y) {
    this->c.setY(y);
}

void circle::setRadius(float radius) {
    this->radius = radius;
}

void circle::calculateBoundingBox() {
    xmin = c.getX() - radius;
    ymin = c.getY() - radius;
    xmax = c.getX() + radius;
    ymax = c.getY() + radius;
}