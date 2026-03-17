# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-src"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-build"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/tmp"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/src"
  "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/uml_cpp/osfes_umlcpp_10_static_members/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
