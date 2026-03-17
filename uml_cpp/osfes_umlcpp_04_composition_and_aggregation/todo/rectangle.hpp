#ifndef RECTANGLE_HPP_
#define RECTANGLE_HPP_

#include "point.hpp"
#include "texture.hpp"

namespace osfes {

    class Rectangle {
      public:
      public:
        // Konstruktor bez tekstury
        Rectangle(double x, double y, double w, double h) : position(x, y), width{w}, height{h}, texture{nullptr} {
        }

        // Konstruktor z teksturą
        Rectangle(double x, double y, double w, double h, Texture* t) : position(x, y), width{w}, height{h}, texture{t} {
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

      private:
        double   height;
        double   width;
        Texture* texture;
        Point    position;
    };

} // namespace osfes

#endif /* RECTANGLE_HPP_ */
