#include "stdafx.h"
#include "ReadFile.h"
FileProcess::FileProcess() {
	this->fileName = "";
}
FileProcess::FileProcess(string name) {
	this->fileName = name;
}
MyColor FileProcess::ReadColor(string color) {
	stringstream ss(color);
	MyColor Color;
	regex colorVal(R"(rgb\(\s*(\d{1,3})\s*,\s*(\d{1,3})\s*,\s*(\d{1,3})\s*\))");
	smatch match;
	if (regex_search(color, match, colorVal)) {

		Color.setRed(stoi(match[1]));
		Color.setGreen(stoi(match[2]));
		Color.setBlue(stoi(match[3]));
	}
	return Color;
}

vector <point> FileProcess::ReadPoint(string Point) {
	vector <point> points;
	points.resize(0);
	stringstream ss(Point);
	string s;
	while (ss >> s) {
		stringstream pointValue(s);
		float x, y;
		char temp;
		pointValue >> x;
		pointValue >> temp;
		pointValue >> y;
		point P(x, y);
		points.push_back(P);
	}
	return points;
}

void FileProcess::ReadStrokeAndFile(map<string, string> attributes, Shape* shape) {
	MyColor color;

	if (attributes["fill"] != "") {
		color = ReadColor(attributes["fill"]);
	}
	if (attributes["fill-opacity"] != "") {
		color.setOpacity(stof(attributes["fill-opacity"]));
	}
	shape->setFillColor(color);

	MyColor stroke;
	if (attributes["stroke"] != "") {
		stroke = ReadColor(attributes["stroke"]);
	}
	if (attributes["stroke-opacity"] != "") {
		stroke.setOpacity(stof(attributes["stroke-opacity"]));
	}
	else if (attributes["stroke-opacity"] == "" && shape->getName() == "polyline") { //dananh add
		stroke.setOpacity(0);
	}
	shape->setStrokeColor(stroke);

	if (attributes["stroke-width"] != "") {
		shape->setStrokeWidth(stof(attributes["stroke-width"]));
	}

}
Shape* FileProcess::Readshape(map<string, string> attributes, string name) {

	Shape* shape = NULL;
	if (name == "rect") {
		cout << " Rect ";

		shape = new rectangle;
		rectangle* temp = dynamic_cast<rectangle*>(shape);

		shape->setName(name);  // dat ten

		this->ReadStrokeAndFile(attributes, shape); // Doc fill va stroke color

		//doc thuoc tinh
		if (attributes["x"] != "") {
			temp->setRecX(stof(attributes["x"]));
		}
		if (attributes["y"] != "") {
			temp->setRecY(stof(attributes["y"]));
		}
		if (attributes["width"] != "") {
			temp->setWidth(stof(attributes["width"]));
		}
		if (attributes["height"] != "") {
			temp->setHeight(stof(attributes["height"]));
		}
	}
	if (name == "circle") {

		shape = new circle;
		circle* temp = dynamic_cast<circle*>(shape);

		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape); // Doc fill va stroke color

		if (attributes["cx"] != "") {
			temp->setCirCx(stof(attributes["cx"]));
		}
		if (attributes["cy"] != "") {
			temp->setCirCy(stof(attributes["cy"]));
		}
		if (attributes["r"] != "") {
			temp->setRadius(stof(attributes["r"]));
		}
	}
	else if (name == "line") {
		shape = new line;
		line* temp = dynamic_cast<line*>(shape);
		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape); // Doc fill va stroke color

		if (attributes["x1"] != "") {
			temp->setX1(stof(attributes["x1"]));
		}
		if (attributes["y1"] != "") {
			temp->setY1(stof(attributes["y1"]));
		}
		if (attributes["x2"] != "") {
			temp->setX2(stof(attributes["x2"]));
		}
		if (attributes["y2"] != "") {
			temp->setY2(stof(attributes["y2"]));
		}
	}
	else if (name == "polyline") {
		shape = new polyline();
		polyline* temp = dynamic_cast<polyline*>(shape);
		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape); // Doc fill va stroke color
		if (attributes["points"] != "") {
			temp->setPoints(ReadPoint(attributes["points"]));
		}
	}
	else if (name == "polygon") {
		shape = new polygon();
		polygon* temp = dynamic_cast<polygon*>(shape);
		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape); // Doc fill va stroke color
		if (attributes["points"] != "") {
			temp->setPoints(ReadPoint(attributes["points"]));
		}
	}
	else if (name == "text") {
		shape = new text;
		text* temp = dynamic_cast<text*>(shape);
		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape);
		if (attributes["font-size"] != "") {
			temp->setFontSize(stof(attributes["font-size"]));
		}
		if (attributes["x"] != "" && attributes["y"] != "") {
			temp->setTextPos(point(stof(attributes["x"]), stof(attributes["y"])));
		}
		if (attributes["font-family"] != "") {
			temp->setFontFamily(attributes["font-family"]);
		}
		if (attributes["text-anchor"] != "") {
			temp->setTextAnchor(attributes["text-anchor"]);
		}
		/*if (attributes["y"] != "") {
			temp->setTextY(stof(attributes["y"]));
		}*/
	}
	else if (name == "ellipse") {
		shape = new ellipse;
		ellipse* temp = dynamic_cast<ellipse*>(shape);
		shape->setName(name);  // dat ten
		this->ReadStrokeAndFile(attributes, shape);
		if (attributes["cx"] != "") {
			temp->setCx(stof(attributes["cx"]));
		}
		if (attributes["cy"] != "") {
			temp->setCy(stof(attributes["cy"]));
		}

		if (attributes["rx"] != "") {
			temp->setRx(stof(attributes["rx"]));
		}
		if (attributes["ry"] != "") {
			temp->setRy(stof(attributes["ry"]));
		}
	}
	return shape;
}

void FileProcess::ShowShape(Shape* shape) {
	if (shape->getName() == "rect") {
		rectangle* temp = dynamic_cast<rectangle*>(shape);
		cout << " name " << temp->getName() << endl;
		cout << " x " << temp->getRecX() << endl;
		cout << " y " << temp->getRecY() << endl;
		cout << " width " << temp->getWidth() << endl;
		cout << " height " << temp->getHeight() << endl;
		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}
	if (shape->getName() == "circle") {
		circle* temp = dynamic_cast<circle*>(shape);
		cout << " radius " << temp->getradius() << endl;
		cout << " cx " << temp->getCirCx() << endl;
		cout << " cy " << temp->getCirCy() << endl;
		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}
	else if (shape->getName() == "line") {
		line* temp = dynamic_cast<line*>(shape);
		cout << " name " << temp->getName() << endl;
		cout << " x1 " << temp->getX1() << endl;
		cout << " y1 " << temp->getY1() << endl;
		cout << " x2 " << temp->getX2() << endl;
		cout << " y2 " << temp->getY2() << endl;
		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}
	else if (shape->getName() == "polyline") {
		polyline* temp = dynamic_cast<polyline*>(shape);

		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}
	else if (shape->getName() == "polygon") {

		polygon* temp = dynamic_cast<polygon*>(shape);
		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}
	else if (shape->getName() == "text") {
		text* temp = dynamic_cast<text*>(shape);
		//cout << " x " << temp->getTextX() << endl;
		//cout << " y " << temp->getTextY() << endl;
		cout << " fontSize " << temp->getFontSize() << endl;
		cout << " content " << temp->getContent() << endl;
		cout << " stroke width " << temp->getStrokeWidth() << endl;
		cout << " fill " << temp->getFillColor().getRed() << " " << temp->getFillColor().getGreen() << " " << temp->getFillColor().getBlue() << " " << temp->getFillColor().getOpacity() << endl;
		cout << " stroke " << temp->getStrokeColor().getRed() << " " << temp->getStrokeColor().getGreen() << " " << temp->getStrokeColor().getBlue() << " " << temp->getStrokeColor().getOpacity() << endl;
	}

}

vector <Shape*> FileProcess::ReadFile() {

	vector <Shape*> figure;
	figure.resize(0);
	fstream fi;
	string name = this->GetFileName();
	fi.open(name.c_str(), ios::in);

	if (fi.fail()) {
		cout << "Cannot open file";
		return figure;
	}
	string s;
	getline(fi, s, '>');
	getline(fi, s, '>');
	while (getline(fi, s, '>')) {
		stringstream ss(s);
		char temp;
		ss >> temp;

		string name;
		ss >> name;


		regex attriPair(R"(\s*([a-zA-Z0-9-]+)=["']([^"']+)["'])");
		smatch match;

		std::map<std::string, std::string> attributes;

		auto it = s.cbegin();
		while (regex_search(it, s.cend(), match, attriPair)) {
			attributes[match[1]] = match[2]; // match[1]: tên thuộc tính, match[2]: giá trị thuộc tính (còn match[0] là nguyên chuỗi khớp)
			it = match[0].second; // Cập nhật vị trí để tìm kiếm tiếp ( trỏ đến vị trí tiếp theo)
		}

		Shape* shape = this->Readshape(attributes, name);
		if (name == "text") {
			getline(fi, s, '>');
			s += '>';
			smatch matchContent;
			regex textPattern(R"((.*?)</text>)");
			if (regex_search(s, matchContent, textPattern)) {
				// match[1] chứa nội dung giữa thẻ <text>
				string content = matchContent[1].str();
				if (shape) {
					text* temp = dynamic_cast<text*> (shape);
					temp->setContent(content);
				}
			}
		}
		if (shape != NULL) {
			figure.push_back(shape);
		}
	}
	fi.close();
	return figure;
}

string FileProcess::GetFileName() {
	return this->fileName;
}


