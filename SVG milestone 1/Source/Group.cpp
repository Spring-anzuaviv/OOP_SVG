#include "stdafx.h"
#include "Group.h"

vector<Shape*> Group::getList() {
	return list;
}
void Group::setList(vector<Shape*> list) {
	this->list = list;
}

void Group::calCenter(double& xCenter, double& yCenter) {
	int xMax = INT_MIN, xMin = INT_MAX, yMax = INT_MIN, yMin = INT_MAX;
	for (Shape* shape : list) {
		shape->calculateBoundingBox();
	}
	for (Shape* shape : list) {
		if (shape->getXmin() < xMin) {
			xMin = shape->getXmin();
		}
		if (shape->getYmin() < yMin) {
			yMin = shape->getYmin();
		}
		if (shape->getXmax() > xMax) {
			xMax = shape->getXmax();
		}
		if (shape->getYmax() > yMax) {
			yMax = shape->getYmax();
		}
	}
	xCenter = xMin + (xMax - xMin) / 2;
	yCenter = yMin + (yMax - yMin) / 2;
}