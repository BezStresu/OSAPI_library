#ifndef CIRCLE_HPP_
#define CIRCLE_HPP_

#include "shape.hpp"

#include <string>


namespace osfes {

    class Circle : public Shape {
      public:
        Circle(double x, double y, double r, Plane& p) : radius(r), Shape(x, y, p) {
        }
        Circle(const Circle& c) : radius(c.radius), Shape(c.getX(), c.getY(), c.getPlane()) {
        }

        virtual std::string getName() const {
            return "Circle";
        }
        virtual double getArea() const {
            return radius * radius * 3.14159265358979323846;
        }
        double getRadius() const {
            return radius;
        }

      private:
        double radius;
    };

} // namespace osfes

#endif /* RECTANGLE_HPP_ */
