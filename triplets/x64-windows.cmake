# custom vcpkg configutarion for Windows -> Windows build
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Windows)
# Work around foonathan-lexy@2025.5.0 -Werror failure on LLVM 23 libc++ macros.
set(VCPKG_C_FLAGS "")
set(VCPKG_CXX_FLAGS "-Wno-pragma-clang-attribute")
