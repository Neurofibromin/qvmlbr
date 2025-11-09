project('qvmlbr', 'cpp',
        version : '0.4',
        default_options : ['cpp_std=c++23', 'warning_level=everything']
)

# Define the headers and sources
headers = [
    'Algorithms.h',
    'Concepts.h',
    'Exceptions.h',
    'Fraction.h',
    'Graph.h',
    'Import.h',
    'Matrix.h',
    'Pair.h',
    'Queue.h',
    'Simplex.h',
    'Stackvector.h',
    'Vector.h'
]

sources = [
    'ExampleMatrices.cpp',
    'Exceptions.cpp'
]

omp = dependency('openmp')

qvmlbr_lib = static_library('qvmlbr_lib',
                            sources + headers,
                            include_directories: include_directories('.'),
                            dependencies : omp
)


executable('qvmlbr', 'main.cpp',
           link_with: qvmlbr_lib,
           cpp_args: ['-Wno-terminate', '-Wno-unused-result', '-Wno-sign-compare', '-fopenmp']
)

subdir('tests')