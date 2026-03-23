project(wot-virtual-clock)

set(SOURCE_FILES
        Core/src/Virtual_Clk.cpp
        Devices/src/Virtual_Clk_device.cpp
        )

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -funsigned-char -fpermissive")

add_library(${PROJECT_NAME} ${SOURCE_FILES})

target_include_directories(${PROJECT_NAME}
	PUBLIC
        ./Core/include
        ./Devices/include
)

target_link_libraries(${PROJECT_NAME}
	PUBLIC
                wot-device-common
                WoTCore
                cpp-logger
                wot-binding-rpi
	)
