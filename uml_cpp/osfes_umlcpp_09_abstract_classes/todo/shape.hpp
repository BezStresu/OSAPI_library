#ifndef SHAPE_HPP_
#define SHAPE_HPP_

#include "plane.hpp"
#include "point.hpp"
#include "texture.hpp"

#include <string>


namespace osfes {

    class Shape {
      public:
        Shape(double x, double y, Plane& p) : position(x, y), plane(p) {
        }
        Shape(Shape& s) : position(s.position), plane(s.plane), texture(s.texture) {
            setTexture(s.texture);
        }
        virtual ~Shape() {
        }

        virtual double      getArea() const = 0;
        virtual std::string getName() const {
            return "Shape";
        }
        Plane& getPlane() const {
            return plane;
        }
        Texture* getTexture() const {
            return texture;
        }
        double getX() const {
            return position.x;
        }
        double getY() const {
            return position.y;
        }
        void setTexture(Texture* t) {
            texture = t;
        }

      private:
        Plane&   plane;
        Point    position;
        Texture* texture;
    };

} // namespace osfes

#endif /* SHAPE_HPP_ */