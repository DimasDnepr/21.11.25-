/*Реалізувати класи :
Shape
Похідні від нього класи :
Circle(r, x, y)
Rectangle(x, y, w, h)
Triangle(x1, y1, x2, y2, x3, y3)
Треба сформувати масив з Shape*
і в нього помістити Circle, Rectangle та Triangle
Записати їх у файл, зчитати файл і вивести інформацію
у консоль.*/

#include<iostream>
#include<fstream>
#include<vector>

class Shape
{
public:
	virtual void show() const = 0;
	virtual void save(std::ostream& out)const = 0;
	virtual ~Shape() {}
};

class Circle :public Shape
{
	double r, x, y;
public:
	Circle(double r, double x, double y) :r(r), x(x), y(y) {}
	void show()const override
	{
		std::cout << "[Circle] Radius: " << r << ", Pos: (" << x 
			<< ", " << y << ")\n";
	}
	void save(std::ostream& out)const override
	{
		out << "C " << r << " " << x << " " << y << "\n";
	}
};

class Rectangle :public Shape
{
	double x, y, w, h;
public:
	Rectangle(double x, double y, double w, double h) :x(x), y(y), w(w), h(h) {}
	void show() const override
	{
		std::cout << "[Rectangle] Pos: (" << x << ", " << y << "), Width: " 
			<< w << ", Height: " << h << "\n";
	}
	void save(std::ostream& out)const override
	{
		out << "R " << x << " " << y << " " << w << " " << h << "\n";
	}
};

class Triangle :public Shape
{
	double x1, y1, x2, y2, x3, y3;
public:
	Triangle(double x1, double y1, double x2, double y2, double x3, double y3)
		:x1(x1), y1(y1), x2(x2), y2(y2), x3(x3), y3(y3) {}
	void show() const override
	{
		std::cout << "[Triangle] P1(" << x1 << "," << y1 << "), P2("
			<< x2 << "," << y2 << "), P3(" << x3 << "," << y3 << ")\n";
	}
	void save(std::ostream& out)const override
	{
		out << "T " << x1 << " " << y1 << " " << x2 << " " << y2 
			<< " " << " " << x3 << " " << y3 << "\n";
	}
};

int main()
{
	std::string path = "result.txt";
	std::vector<Shape*>shapes;
	shapes.push_back(new Circle(10.5, 0, 0));
	shapes.push_back(new Rectangle(5, 5, 20, 10));
	shapes.push_back(new Triangle(0, 0, 3, 0, 0, 4));

	std::ofstream fout(path);
	if (fout.is_open())
	{
		for (const auto& s : shapes)
		{
			s->save(fout);
		}
		fout.close();
		std::cout << "Data saved to: " << path << "\n\n";
	}

	for (auto s : shapes)delete s;
	shapes.clear();

	std::ifstream fin(path);
	if (fin.is_open())
	{
		char type;
		while (fin >> type)
		{
			if (type == 'C')
			{
				double r, x, y;
				fin >> r >> x >> y;
				shapes.push_back(new Circle(r, x, y));
			}
			else if (type == 'R')
			{
				double x, y, w, h;
				fin >> x >> y >> w >> h;
				shapes.push_back(new Rectangle(x, y, w, h));			
			}
			else if (type == 'T')
			{
				double x1, y1, x2, y2, x3, y3;
				fin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
				shapes.push_back(new Triangle(x1, y1, x2, y2, x3, y3));
			}
		}
		fin.close();
	}

	std::cout << "Date loaded from file:\n";
	for (const auto& s : shapes)
	{
		s->show();
		delete s;
	}
}