set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.16.0
        #        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(qvmlbr_tests
        concept_tests.cpp
        exception_tests.cpp
        fraction_tests.cpp
        graph_tests.cpp
        matrix_det_rank_tests.cpp
        matrix_inverse_tests.cpp
        matrix_linear_solver_bareiss_tests.cpp
        matrix_linear_solver_gauss_tests.cpp
        matrix_row_echelon_form_tests.cpp
        matrix_tests.cpp
        pair_tests.cpp
        queue_tests.cpp
        stackvector_tests.cpp
        vector_tests.cpp
)
target_link_libraries(qvmlbr_tests PRIVATE qvmlbr_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(qvmlbr_tests)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-terminate")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unused-result")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-sign-compare")