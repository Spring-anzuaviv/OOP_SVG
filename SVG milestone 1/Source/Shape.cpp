#include "stdafx.h"
#include "Shape.h"

Shape::Shape() {
	strokeWidth = 0;
	xmax = 0;
	ymax = 0;
	ymin = 0;
	xmin = 0;
}

Shape::Shape(MyColor stroke, float strokeW, MyColor fill, string shapeName) : strokeColor(stroke), strokeWidth(strokeW), fillColor(fill), name(shapeName), xmin(0), ymin(0), xmax(0), ymax(0) {}

MyColor Shape::getStrokeColor() {
	return this->strokeColor;
}

float Shape::getStrokeWidth() {
	return this->strokeWidth;
}

MyColor Shape::getFillColor() {
	return this->fillColor;
}

float Shape::getXmax() {
	return this->xmax;
}

float Shape::getXmin() {
	return this->xmin;
}

float Shape::getYmax() {
	return this->ymax;
}

float Shape::getYmin() {
	return this->ymin;
}

string Shape::getName(){
	return this->name;
}

void Shape::setStrokeColor(MyColor strokeColor) {
	this->strokeColor = strokeColor;
}

void Shape::setStrokeWidth(float strokeWidth) {
	this->strokeWidth = strokeWidth;
}

void Shape::setFillColor(MyColor fillColor) {
	this->fillColor = fillColor;
}

void Shape::setXmin(float x) {
	this->xmin = x;
}

void Shape::setXmax(float x) {
	this->xmax = x;
}

void Shape::setYmin(float y) {
	this->ymin = y;
}

void Shape::setYmax(float y) {
	this->ymax = y;
}

void Shape::setName(string name) {
	this->name = name;
}
int Shape::nameTonum() {
	if (name == "rect") return 1;
	if (name == "circle") return 2;
	if (name == "polygon") return 3;
	if (name == "polyline") return 4;
	if (name == "line") return 5;
	if (name == "text") return 6;
	if (name == "ellipse") return 7;
	return -1;
}