#ifndef PLANE_HPP_
#define PLANE_HPP_

namespace osfes {

    class Plane {
      public:
        Plane(double w, double h) : width{w}, height{h} {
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

#endif /* PLANE_HPP_ */
