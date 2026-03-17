#ifndef MY_CLASS_HPP_
#define MY_CLASS_HPP_

class MyClass {
  public:
    int publicAttribute;

    MyClass() {
    }
    virtual ~MyClass() {
    }

    void setPrivateAttribute(int privateAttr) {
        privateAttribute = privateAttr;
    }

    int getPrivateAttribute() {
        return privateAttribute;
    }

    long multiply() {
        return static_cast<long>(privateAttribute) * publicAttribute;
    }

    long multiply(int a) {
        return static_cast<long>(privateAttribute) * a;
    }

  private:
    int privateAttribute;
};

#endif /* MY_CLASS_HPP_ */