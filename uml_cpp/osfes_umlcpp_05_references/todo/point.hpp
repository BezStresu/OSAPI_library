#ifndef POINT_HPP_
#define POINT_HPP_

namespace osfes {

    class Point {
      public:
        Point(double xpos, double ypos) : x{xpos}, y{ypos} {
        }
        double x;
        double y;
    };

} // namespace osfes

#endif /* POINT_HPP_ */
