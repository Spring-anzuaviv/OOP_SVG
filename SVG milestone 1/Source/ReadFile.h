#pragma once
#ifndef _READFILE_H
#define _READFILE_H
#pragma once

#include "Lib.h"

#include "Figure.h"

class FileProcess {
	string fileName;
public:
	string GetFileName();
	FileProcess();
	FileProcess(string);
	MyColor ReadColor(string);
	vector <point> ReadPoint(string);
	void ReadStrokeAndFile(map<string, string>, Shape*);
	Shape* Readshape(map<string, string>, string);
	vector <Shape*> ReadFile();
	void ShowShape(Shape*);
};

#endif
