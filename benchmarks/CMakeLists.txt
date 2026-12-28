add_executable(benchmark_compressor
    benchmark_compression.cpp
)
include(FetchContent)

FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark
    GIT_BRANCH main
    GIT_TAG v1.10.0
)
set(BENCHMARK_DOWNLOAD_DEPENDENCIES ON)

FetchContent_MakeAvailable(benchmark)

target_link_libraries(benchmark_compressor PRIVATE benchmark::benchmark_main)
target_link_libraries(benchmark_compressor PRIVATE texture-compressor)
