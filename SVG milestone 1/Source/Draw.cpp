#include "stdafx.h"
#include "Draw.h"
void Draw::drawRectangle(Graphics& graphics, rectangle* rect) {
	GraphicsState save = graphics.Save();

	SolidBrush fillBrush(Color((rect->getFillColor().getOpacity() * 255), rect->getFillColor().getRed(), rect->getFillColor().getGreen(), rect->getFillColor().getBlue()));

	Pen pen(Color(rect->getStrokeColor().getOpacity() * 255, rect->getStrokeColor().getRed(), rect->getStrokeColor().getGreen(), rect->getStrokeColor().getBlue()), rect->getStrokeWidth());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	graphics.FillRectangle(&fillBrush, rect->getRecX(), rect->getRecY(), rect->getWidth(), rect->getHeight());

	graphics.DrawRectangle(&pen, rect->getRecX(), rect->getRecY(), rect->getWidth(), rect->getHeight());
	graphics.Restore(save);

}
void Draw::drawCircle(Graphics& graphics, circle* cir) {
	GraphicsState save = graphics.Save();

	SolidBrush fillBrush(Color(cir->getFillColor().getOpacity() * 255, cir->getFillColor().getRed(), cir->getFillColor().getGreen(), cir->getFillColor().getBlue()));
	graphics.FillEllipse(&fillBrush, cir->getCirCx() - cir->getradius(), cir->getCirCy() - cir->getradius(), cir->getradius() * 2, cir->getradius() * 2);

	Pen pen(Color(cir->getStrokeColor().getOpacity() * 255, cir->getStrokeColor().getRed(), cir->getStrokeColor().getGreen(), cir->getStrokeColor().getBlue()), cir->getStrokeWidth());
	
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);
	graphics.FillEllipse(&fillBrush, cir->getCirCx() - cir->getradius(), cir->getCirCy() - cir->getradius(), cir->getradius() * 2, cir->getradius() * 2);

	graphics.DrawEllipse(&pen, cir->getCirCx() - cir->getradius(), cir->getCirCy() - cir->getradius(), cir->getradius() * 2, cir->getradius() * 2);
	graphics.Restore(save);
}

void Draw::drawText(Graphics& graphics, text* text) {
	GraphicsState save = graphics.Save();

	wstring_convert<codecvt_utf8<wchar_t>> converter;
	wstring wContent = converter.from_bytes(text->getContent());
	wstring wFontFamily = converter.from_bytes(text->getFontFamily());
	FontFamily fontFamily(wFontFamily.c_str());

	int gdiFontStyle = FontStyleRegular;
	if (text->getFontStyle() == "bold") {
		gdiFontStyle = FontStyleBold;
	}
	else if (text->getFontStyle() == "italic") {
		gdiFontStyle = FontStyleItalic;
	}
	else{
		gdiFontStyle = FontStyleRegular;
	}
	Font font(&fontFamily, text->getFontSize(), gdiFontStyle, UnitPixel);
	PointF textPosition;

	StringFormat stringFormat;
	
	RectF layoutRect;
	graphics.MeasureString(wContent.c_str(), -1, &font, PointF(0, 0), &layoutRect);
	if (text->getTextAnchor() == "middle") {
		textPosition = PointF(text->getTextPos().getX() - text->getFontSize() / 25, text->getTextPos().getY() - text->getFontSize() / 4 - layoutRect.Height * 0.7);
		stringFormat.SetAlignment(StringAlignmentCenter);
		stringFormat.SetLineAlignment(StringAlignmentCenter);
	}
	else if (text->getTextAnchor() == "end") {
		textPosition = PointF(text->getTextPos().getX() + text->getFontSize() / 6.5, text->getTextPos().getY() + text->getFontSize() / 2.8 - layoutRect.Height * 0.7);
		stringFormat.SetAlignment(StringAlignmentFar);
		stringFormat.SetLineAlignment(StringAlignmentFar);
	}
	else {
		textPosition = PointF(text->getTextPos().getX() - text->getFontSize() / 7,
			text->getTextPos().getY() - layoutRect.Height * 0.7);
		stringFormat.SetAlignment(StringAlignmentNear);
		stringFormat.SetLineAlignment(StringAlignmentNear);
	}

	SolidBrush fillBrush(Color(text->getFillColor().getOpacity() * 255,
		text->getFillColor().getRed(),
		text->getFillColor().getGreen(),
		text->getFillColor().getBlue()));

	graphics.SetSmoothingMode(SmoothingModeAntiAlias);
	graphics.DrawString(wContent.c_str(), -1, &font, textPosition, &stringFormat, &fillBrush);
	graphics.Restore(save);
}

void Draw::drawPolyline(Graphics& graphics, polyline* polyline) {
	GraphicsState save = graphics.Save();

	if (!polyline || polyline->getPoints().size() < 2) return; 
	SolidBrush fillBrush(Color(polyline->getFillColor().getOpacity() * 255,
		polyline->getFillColor().getRed(),
		polyline->getFillColor().getGreen(),
		polyline->getFillColor().getBlue()));
	vector<point> points = polyline->getPoints();
	size_t numPoints = points.size();
	PointF* gdiPoints = new PointF[numPoints];
	for (size_t i = 0; i < numPoints; ++i) {
		gdiPoints[i].X = points[i].getX();
		gdiPoints[i].Y = points[i].getY();
	}
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);
	graphics.FillPolygon(&fillBrush, gdiPoints, numPoints);


	Pen pen(Color(polyline->getStrokeColor().getOpacity() * 255,
		polyline->getStrokeColor().getRed(),
		polyline->getStrokeColor().getGreen(),
		polyline->getStrokeColor().getBlue()),
		polyline->getStrokeWidth()); 

	graphics.DrawLines(&pen, gdiPoints, numPoints);
	graphics.Restore(save);

	delete[] gdiPoints;
}
void Draw::drawPolygon(Graphics& graphics, polygon* polygon) {
	GraphicsState save = graphics.Save();

	SolidBrush fillBrush(Color(polygon->getFillColor().getOpacity() * 255, polygon->getFillColor().getRed(), polygon->getFillColor().getGreen(), polygon->getFillColor().getBlue()));
	PointF* gdiPoints = new PointF[polygon->getPoints().size()];
	vector<point> points = polygon->getPoints();
	for (size_t i = 0; i < polygon->getPoints().size(); ++i) {
		gdiPoints[i].X = points[i].getX();
		gdiPoints[i].Y = points[i].getY();
	}
	Pen pen(Color(polygon->getStrokeColor().getOpacity() * 255, polygon->getStrokeColor().getRed(), polygon->getStrokeColor().getGreen(), polygon->getStrokeColor().getBlue()), polygon->getStrokeWidth());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	graphics.FillPolygon(&fillBrush, gdiPoints, points.size());
	graphics.DrawPolygon(&pen, gdiPoints, points.size());
	graphics.Restore(save);

	delete[] gdiPoints;
}
void Draw::drawEllipse(Graphics& graphics, ellipse* ellipse) {
	GraphicsState save = graphics.Save();
	float x = ellipse->getCx() - ellipse->getRx();
	float y = ellipse->getCy() - ellipse->getRy();

	SolidBrush fillBrush(Color(ellipse->getFillColor().getOpacity() * 255, ellipse->getFillColor().getRed(), ellipse->getFillColor().getGreen(), ellipse->getFillColor().getBlue()));
	Pen pen(Color(ellipse->getStrokeColor().getOpacity() * 255, ellipse->getStrokeColor().getRed(), ellipse->getStrokeColor().getGreen(), ellipse->getStrokeColor().getBlue()), ellipse->getStrokeWidth());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	graphics.FillEllipse(&fillBrush, x, y , ellipse->getRx() * 2, ellipse->getRy() * 2);
	graphics.DrawEllipse(&pen, x, y , ellipse->getRx() * 2, ellipse->getRy() * 2);
	graphics.Restore(save);
}
void Draw::drawLine(Graphics& graphics, line* line) {
	GraphicsState save = graphics.Save();

	Pen pen(Color(line->getStrokeColor().getOpacity() * 255, line->getStrokeColor().getRed(), line->getStrokeColor().getGreen(), line->getStrokeColor().getBlue()), line->getStrokeWidth());
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	graphics.DrawLine(&pen, line->getX1(), line->getY1(), line->getX2(), line->getY2());
	graphics.Restore(save);

}
void Draw::drawGroup(Graphics& graphics, Group &group, float angle, float scale, float transX, float transY) {
	double x = 0, y = 0;
	group.calCenter(x, y); // center of image
	graphics.TranslateTransform(transX, transY);

	graphics.TranslateTransform(x+ transX, y + transY); 
	graphics.RotateTransform(angle);
	graphics.ScaleTransform(scale, scale); 
	graphics.TranslateTransform(-(x+ transX), -(y+transY));


	//if (group.getList().size() == 0) {
	//	//	Graphics graphics(hdc);
	//	Pen pen(Color(255, 0, 0, 0)); 
	//	graphics.DrawRectangle(&pen, 0, 0, 200, 100);
	//}
	//if (y == 0 && x == 0) {
	//	//Graphics graphics(hdc);
	//	Pen pen(Color(255, 0, 0, 0));
	//	graphics.DrawRectangle(&pen, 0, 0, 200, 100);
	//}
	for (Shape* shape : group.getList()) {
		int id = shape->nameTonum();
		switch (id) {
			case 1:
			{
				rectangle* rect = dynamic_cast<rectangle*>(shape);
				drawRectangle(graphics, rect);
				break;
			}

			case 2:
			{
				circle* cir = dynamic_cast<circle*> (shape);
				drawCircle(graphics, cir);
				break;
			}
			case 3:
			{
				polygon* pg = dynamic_cast<polygon*> (shape);
				drawPolygon(graphics, pg);
				break;
			}
			case 4:
			{
				polyline* pl = dynamic_cast<polyline*> (shape);
				drawPolyline(graphics, pl);
				break;
			}
			case 5:
			{
				line* l = dynamic_cast<line*> (shape);
				drawLine(graphics, l);
				break;
			}
			case 6:
			{
				text* t = dynamic_cast<text*> (shape);
				drawText(graphics, t);
				break;
			}
			case 7:
			{
				ellipse* e = dynamic_cast<ellipse*> (shape);
				drawEllipse(graphics, e);
				break;
			}
			default:
			{
				break;
			}
		}
	}

}