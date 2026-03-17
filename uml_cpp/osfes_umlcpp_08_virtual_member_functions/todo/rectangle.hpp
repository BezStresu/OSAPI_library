#ifndef RECTANGLE_HPP_
#define RECTANGLE_HPP_

#include "plane.hpp"
#include "point.hpp"
#include "texture.hpp"

#include <string>


namespace osfes {

    class Rectangle {
      public:
        Rectangle(double x, double y, double w, double h, Plane& p) : position(x, y), width(w), height(h), plane(p) {
        }
        Rectangle(const Rectangle& r) : position(r.position), width(r.width), height(r.height), plane(r.plane), texture(r.texture) {
        }
        ~Rectangle() {
        }

        virtual std::string getName() const {
            return "Rectangle";
        }
        double getHeight() const {
            return height;
        }
        double getWidth() const {
            return width;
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
        Plane& getPlane() const {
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
