set(target ${MP2_TESTS})

file(GLOB hdrs "*.h*" "${MP2_INCLUDE}/*.h*")
file(GLOB srcs "*.cpp")

add_executable(${target} ${srcs} ${hdrs})

target_include_directories(${target} PRIVATE ${MP2_INCLUDE} gtest)
target_link_libraries(${target} gtest)