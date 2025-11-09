# should work but doesn't
# gtest_dep = dependency('gtest', main: true, required: true)

gtest_proj = subproject('gtest', required: true)
#gtest_dep = gtest_proj.get_variable('gtest_dep', kwargs: {'main': true})
# If the above fails during configure, use this:
gtest_dep = gtest_proj.get_variable('gtest_main_dep')

test_sources = [
    'concept_tests.cpp',
    'exception_tests.cpp',
    'fraction_tests.cpp',
    'graph_tests.cpp',
    'matrix_det_rank_tests.cpp',
    'matrix_inverse_tests.cpp',
    'matrix_linear_solver_bareiss_tests.cpp',
    'matrix_linear_solver_gauss_tests.cpp',
    'matrix_row_echelon_form_tests.cpp',
    'matrix_tests.cpp',
    'pair_tests.cpp',
    'queue_tests.cpp',
    'stackvector_tests.cpp',
    'vector_tests.cpp'
]

test_exe = executable('qvmlbr_tests',
                      test_sources,
                      link_with: qvmlbr_lib,
                      dependencies: gtest_dep,
                      include_directories: include_directories('..'),
                      cpp_args: ['-Wno-terminate', '-Wno-unused-result', '-Wno-sign-compare', '-fopenmp']
)

test('unit tests', test_exe)