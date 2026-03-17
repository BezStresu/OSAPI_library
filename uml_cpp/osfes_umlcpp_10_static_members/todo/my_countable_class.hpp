#ifndef MYCOUNTTABLECLASS_HPP_
#define MYCOUNTTABLECLASS_HPP_

namespace osfes {

    class MyCountableClass {
      public:
        MyCountableClass() {
            myNumber = count;
            ++count;
        }
        static int getCount() {
            return count;
        }
        int getMyNumber() {
            return myNumber;
        }

      private:
        inline static int count = 0;
        int               myNumber;
    };

} // namespace osfes

#endif /* MYCOUNTTABLECLASS_HPP_ */
