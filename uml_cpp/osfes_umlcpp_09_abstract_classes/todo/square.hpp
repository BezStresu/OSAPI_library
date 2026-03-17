#ifndef SQUARE_HPP_
#define SQUARE_HPP_

#include "rectangle.hpp"

#include <string>


namespace osfes {

    class Square : public Rectangle {
      public:
        Square(double w, double y, double width, Plane& plane) : Rectangle(w, y, width, width, plane) {
        }
        Square(const Square& s) : Rectangle(s) {
        }
        virtual ~Square() {
        }

        virtual std::string getName() const {
            return "Square";
        }
    };

} // namespace osfes

#endif /* SQUARE_HPP_ */
