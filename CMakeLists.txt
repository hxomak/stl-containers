cmake_minimum_required(VERSION 4.1)
project(include/stl)

set(CMAKE_CXX_STANDARD 26)

add_executable(stl main.cpp
        include/stl/allocator_traits.hpp
        include/stl/basic_allocator.hpp
        include/stl/pointer_traits.hpp
        include/stl/iterator_traits.hpp
        include/stl/reverse_iterator.hpp
        include/stl/insert_iterator.hpp
        include/stl/move_iterator.hpp
        include/stl/array.hpp
        include/stl/memory.hpp
        include/stl/vector.hpp
        include/stl/normal_iterator.hpp)
