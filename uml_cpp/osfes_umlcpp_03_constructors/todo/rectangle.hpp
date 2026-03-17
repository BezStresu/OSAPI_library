#ifndef RECTANGLE_HPP_
#define RECTANGLE_HPP_

namespace osfes {
    class Rectangle {
      public:
        Rectangle(double w, double h);
        double getWidth();
        double getHeight();
        virtual ~Rectangle();

      private:
        double width;
        double height;
    };
} // namespace osfes

osfes::Rectangle::Rectangle(double w, double h) {
    width  = w;
    height = h;
}

osfes::Rectangle::~Rectangle() {
    // TODO Auto-generated destructor stub
}

double osfes::Rectangle::getWidth() {
    return width;
}
double osfes::Rectangle::getHeight() {
    return height;
}
#endif /* RECTANGLE_HPP_ */