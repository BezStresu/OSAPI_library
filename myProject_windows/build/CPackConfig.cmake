# This file will be configured to contain variables for CPack. These variables
# should be set in the CMake list file of the project before CPack module is
# included. The list of available CPACK_xxx variables and their associated
# documentation may be obtained using
#  cpack --help-variable-list
#
# Some variables are common to all generators (e.g. CPACK_PACKAGE_NAME)
# and some are specific to a generator
# (e.g. CPACK_NSIS_EXTRA_INSTALL_COMMANDS). The generator specific variables
# usually begin with CPACK_<GENNAME>_xxxx.


set(CPACK_BUILD_SOURCE_DIRS "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows;C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/build")
set(CPACK_CMAKE_GENERATOR "Ninja")
set(CPACK_COMPONENTS_ALL "")
set(CPACK_COMPONENT_UNSPECIFIED_HIDDEN "TRUE")
set(CPACK_COMPONENT_UNSPECIFIED_REQUIRED "TRUE")
set(CPACK_DEFAULT_PACKAGE_DESCRIPTION_FILE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/cmake/share/cmake-3.28/Templates/CPack.GenericDescription.txt")
set(CPACK_DEFAULT_PACKAGE_DESCRIPTION_SUMMARY "myproject_windows built using CMake")
set(CPACK_GENERATOR "TGZ;DEB")
set(CPACK_INNOSETUP_ARCHITECTURE "x64")
set(CPACK_INSTALL_CMAKE_PROJECTS "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/build;myproject_windows;ALL;/")
set(CPACK_INSTALL_PREFIX "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/release")
set(CPACK_MODULE_PATH "")
set(CPACK_NSIS_DISPLAY_NAME "cunit 3.4.4")
set(CPACK_NSIS_INSTALLER_ICON_CODE "")
set(CPACK_NSIS_INSTALLER_MUI_ICON_CODE "")
set(CPACK_NSIS_INSTALL_ROOT "$PROGRAMFILES64")
set(CPACK_NSIS_PACKAGE_NAME "cunit 3.4.4")
set(CPACK_NSIS_UNINSTALL_NAME "Uninstall")
set(CPACK_OBJCOPY_EXECUTABLE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/clang/bin/objcopy.exe")
set(CPACK_OBJDUMP_EXECUTABLE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/clang/bin/objdump.exe")
set(CPACK_OUTPUT_CONFIG_FILE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/build/CPackConfig.cmake")
set(CPACK_PACKAGE_CONTACT "inorton@gmail.com")
set(CPACK_PACKAGE_DEFAULT_LOCATION "/")
set(CPACK_PACKAGE_DESCRIPTION "CUnit")
set(CPACK_PACKAGE_DESCRIPTION_FILE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/cmake/share/cmake-3.28/Templates/CPack.GenericDescription.txt")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "The CUnity fork of the CUnit unit test framework")
set(CPACK_PACKAGE_FILE_NAME "cunit-3.4.4")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "cunit 3.4.4")
set(CPACK_PACKAGE_INSTALL_REGISTRY_KEY "cunit 3.4.4")
set(CPACK_PACKAGE_NAME "cunit")
set(CPACK_PACKAGE_RELOCATABLE "true")
set(CPACK_PACKAGE_VENDOR "CUnity")
set(CPACK_PACKAGE_VERSION "3.4.4")
set(CPACK_PACKAGE_VERSION_MAJOR "3")
set(CPACK_PACKAGE_VERSION_MINOR "4")
set(CPACK_PACKAGE_VERSION_PATCH "4")
set(CPACK_READELF_EXECUTABLE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/clang/bin/readelf.exe")
set(CPACK_RESOURCE_FILE_LICENSE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/cmake/share/cmake-3.28/Templates/CPack.GenericLicense.txt")
set(CPACK_RESOURCE_FILE_README "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/cmake/share/cmake-3.28/Templates/CPack.GenericDescription.txt")
set(CPACK_RESOURCE_FILE_WELCOME "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/vscode-osfes/vscode-osfes/tools/cmake/share/cmake-3.28/Templates/CPack.GenericWelcome.txt")
set(CPACK_SET_DESTDIR "OFF")
set(CPACK_SOURCE_7Z "ON")
set(CPACK_SOURCE_GENERATOR "7Z;ZIP")
set(CPACK_SOURCE_OUTPUT_CONFIG_FILE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/build/CPackSourceConfig.cmake")
set(CPACK_SOURCE_ZIP "ON")
set(CPACK_SYSTEM_NAME "win64")
set(CPACK_THREADS "1")
set(CPACK_TOPLEVEL_TAG "win64")
set(CPACK_WIX_SIZEOF_VOID_P "8")

if(NOT CPACK_PROPERTIES_FILE)
  set(CPACK_PROPERTIES_FILE "C:/Users/Jakub/Desktop/Studia/Sem9/OSFES/412065/myProject_windows/build/CPackProperties.cmake")
endif()

if(EXISTS ${CPACK_PROPERTIES_FILE})
  include(${CPACK_PROPERTIES_FILE})
endif()
