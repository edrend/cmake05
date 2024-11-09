#pragma once

class Point {
public:
  Point():
  _x{0},_y{0}{};
  Point(double x, double y):_x{x}, _y{y}{};
  void print();
private:
 double _x,_y;
};
