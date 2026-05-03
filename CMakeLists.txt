cmake_minimum_required(VERSION 3.20)

project(historical_refiner VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-march=native" HISTORICAL_REFINER_HAS_MARCH_NATIVE)

add_library(historical_refiner_lib
    src/app/BatchProcessor.cpp
    src/compute/Backend.cpp
    src/indicators/AtrIndicator.cpp
    src/indicators/BollingerBandsIndicator.cpp
    src/indicators/EmaIndicator.cpp
    src/indicators/IndicatorRegistry.cpp
    src/indicators/MacdIndicator.cpp
    src/indicators/MomentumIndicator.cpp
    src/indicators/RocIndicator.cpp
    src/indicators/RsiIndicator.cpp
    src/indicators/SmaIndicator.cpp
    src/indicators/StochasticIndicator.cpp
    src/io/CsvReader.cpp
    src/io/CsvWriter.cpp
)

target_include_directories(historical_refiner_lib PUBLIC src)
target_compile_options(historical_refiner_lib PRIVATE
    $<$<AND:$<CONFIG:Release>,$<BOOL:${HISTORICAL_REFINER_HAS_MARCH_NATIVE}>>:-march=native>
)

if(APPLE)
    enable_language(OBJCXX)
    target_sources(historical_refiner_lib PRIVATE src/compute/MetalAvailability.mm)
    target_link_libraries(historical_refiner_lib PRIVATE "-framework Metal" "-framework Foundation")
else()
    target_sources(historical_refiner_lib PRIVATE src/compute/MetalAvailabilityStub.cpp)
endif()

add_executable(historical-refiner src/main.cpp)
target_link_libraries(historical-refiner PRIVATE historical_refiner_lib)
target_compile_options(historical-refiner PRIVATE
    $<$<AND:$<CONFIG:Release>,$<BOOL:${HISTORICAL_REFINER_HAS_MARCH_NATIVE}>>:-march=native>
)

enable_testing()

add_executable(indicator_tests tests/indicator_tests.cpp)
target_link_libraries(indicator_tests PRIVATE historical_refiner_lib)
add_test(NAME indicator_tests COMMAND indicator_tests)

add_executable(pipeline_tests tests/pipeline_tests.cpp)
target_link_libraries(pipeline_tests PRIVATE historical_refiner_lib)
add_test(NAME pipeline_tests COMMAND pipeline_tests)
