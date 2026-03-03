#ifndef _GROUP_H_
#define _GROUP_H_
#include <vector>
#include "Shape.h"
using namespace std;
class Group {
private:
	vector<Shape*> list;
public:
	vector<Shape*> getList();
	void setList(vector<Shape*> list);

	void calCenter(double&, double&);
};
#endif // !_GROUP_H_

