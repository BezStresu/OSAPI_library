#ifndef NAMESPACES_HPP_
#define NAMESPACES_HPP_

namespace osfes {
    namespace nested {
        class MyNestedClass {};
        namespace deeply {
            class MyDeeplyNestedClass {};
        } // namespace deeply
    }     // namespace nested
} // namespace osfes


#endif /* NAMESPACES_HPP_ */