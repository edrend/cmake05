#pragma once

#include <functional>
#include <compare>

class Point {
public:
  Point():
  _x{0},_y{0}{};
  Point(double x, double y):_x{x}, _y{y}{};

  double x()const {return _x;} ;
  double y()const {return _y;} ;

  auto operator<=>(const Point&) const = default;

  void print();
private:
 double _x,_y;
};

namespace std {
  template <>
  struct hash<Point> {
    size_t operator()(const Point& p) const {
      return hash<double>{}(p.x()) ^ (hash<double>{}(p.y()) << 1);
    }
  };
}
