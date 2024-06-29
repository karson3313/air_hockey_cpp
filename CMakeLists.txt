project(AirHockey)

add_compile_options(-Wall -Wextra -pedantic -Werror=return-type -Werror=parentheses -Werror=vla -Werror=array-bounds -Wcast-qual -Wmaybe-uninitialized)

find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

IF (WIN32)
    # Include local sfml cmake config
    set(SFML_DIR "C:/lib/SFML-2.5.1/lib/cmake/SFML")
    # Link sfml statically (Optional)
    set(SFML_STATIC_LIBRARIES TRUE)
ENDIF()

set(CMAKE_CXX_STANDARD 17)

add_executable(AirHockey AHmain.cpp
        AHManager.cpp
        AHManager.h
        Puck.cpp
        Puck.h
        Stick.cpp
        Stick.h
        AHMultiView.cpp
        AHMultiView.h
        AHMultiController.cpp
        AHMultiController.h
        AHSingleController.cpp
        AHSingleController.h
        AHSingleView.cpp
        AHSingleView.h
)

target_link_libraries(AirHockey sfml-graphics)