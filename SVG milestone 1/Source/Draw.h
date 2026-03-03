#ifndef _DRAW_H_
#define _DRAW_H_

#include "Lib.h"
#include "Figure.h"
class Draw {

	public:
		void drawRectangle(Graphics& graphics, rectangle* rect);
		void drawCircle(Graphics& graphics, circle* cir);
		void drawText(Graphics& graphics, text* text);
		void drawPolyline(Graphics& graphics, polyline* polyline);
		void drawPolygon(Graphics& graphics, polygon* polygon);
		void drawEllipse(Graphics& graphics, ellipse* elipse);
		void drawLine(Graphics& graphics, line* line);

		void drawGroup(Graphics& graphics, Group &group, float angle, float scale, float transX, float transY);
	};

#endif // !_DRAW_H_

