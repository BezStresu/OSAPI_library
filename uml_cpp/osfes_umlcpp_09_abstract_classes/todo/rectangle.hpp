#ifndef RECTANGLE_HPP_
#define RECTANGLE_HPP_

#include "plane.hpp"
#include "shape.hpp"

#include <string>


namespace osfes {

    class Rectangle : public Shape {
      public:
        Rectangle(double x, double y, double w, double h, Plane& p) : width(w), height(h), Shape(x, y, p) {
        }
        Rectangle(const Rectangle& r) : width(r.width), height(r.height), Shape(r.getX(), r.getY(), r.getPlane()) {
            setTexture(r.getTexture());
        }
        virtual ~Rectangle() {
        }

        virtual std::string getName() const {
            return "Rectangle";
        }
        virtual double getArea() const {
            return width * height;
        }
        double getHeight() const {
            return height;
        }
        double getWidth() const {
            return width;
        }

      private:
        double height;
        double width;
    };

} // namespace osfes

#endif /* RECTANGLE_HPP_ */
