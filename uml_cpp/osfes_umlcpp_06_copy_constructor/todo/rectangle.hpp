#ifndef RECTANGLE_HPP_
#define RECTANGLE_HPP_

#include "plane.hpp"
#include "point.hpp"
#include "texture.hpp"


namespace osfes {

    class Rectangle {
      public:
        Rectangle(double x, double y, double w, double h, Plane& p) : position(x, y), width(w), height(h), plane(p) {
        }
        Rectangle(const Rectangle& r) : position(r.position), width(r.width), height(r.height), plane(r.plane), texture(r.texture) {
        }

        double getHeight() {
            return height;
        }
        double getWidth() {
            return width;
        }
        Texture* getTexture() {
            return texture;
        }
        double getX() {
            return position.x;
        }
        double getY() {
            return position.y;
        }
        void setTexture(Texture* t) {
            texture = t;
        }
        Plane& getPlane() {
            return plane;
        }

      private:
        double   height;
        double   width;
        Texture* texture;
        Point    position;
        Plane&   plane;
    };

} // namespace osfes

#endif /* RECTANGLE_HPP_ */
