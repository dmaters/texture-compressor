#include <benchmark/benchmark.h>

#include <array>
#include <cstdint>
#include <random>
#include <texture_compressor/compression.hpp>

static const int BlockCount = 4096;

template <typename ColorType>
static std::vector<std::array<ColorType, 16>> genData() {
	std::mt19937 rng(11);
	std::vector<std::array<ColorType, 16>> data(BlockCount);
	for (auto& block : data)
		for (auto& pixel : block)
			for (auto& channel : pixel) channel = (uint8_t)rng();

	return std::move(data);
}

static void bm_compress_BC1(benchmark::State& state) {
	auto data = genData<texture_compressor::RGB8>();

	texture_compressor::BC1 output = 0;
	std::size_t i = 0;
	for (auto _ : state) {
		texture_compressor::compress_BC1(data[(i++) % BlockCount], &output);
		benchmark::DoNotOptimize(output);
	}

	state.counters["pixel_per_seconds"] =
		benchmark::Counter(16, benchmark::Counter::kIsIterationInvariantRate);

	state.counters["2048x2048"] = benchmark::Counter(
		1.0 / 262144,
		benchmark::Counter::kIsIterationInvariantRate |
			benchmark::Counter::kInvert
	);
}

static void bm_compress_BC1A(benchmark::State& state) {
	auto data = genData<texture_compressor::RGBA8>();

	texture_compressor::BC1 output = 0;
	std::size_t i = 0;
	for (auto _ : state) {
		texture_compressor::compress_BC1(data[(i++) % BlockCount], &output);
		benchmark::DoNotOptimize(output);
	}

	state.counters["pixel_per_seconds"] =
		benchmark::Counter(16, benchmark::Counter::kIsIterationInvariantRate);

	state.counters["2048x2048"] = benchmark::Counter(
		1.0 / 262144,
		benchmark::Counter::kIsIterationInvariantRate |
			benchmark::Counter::kInvert
	);
}

static void bm_compress_BC4(benchmark::State& state) {
	auto data = genData<texture_compressor::R8>();

	texture_compressor::BC4 output = 0;
	std::size_t i = 0;
	for (auto _ : state) {
		texture_compressor::compress_BC4(data[(i++) % BlockCount], &output);
		benchmark::DoNotOptimize(output);
	}

	state.counters["pixel_per_seconds"] =
		benchmark::Counter(16, benchmark::Counter::kIsIterationInvariantRate);

	state.counters["2048x2048"] = benchmark::Counter(
		1.0 / 262144,
		benchmark::Counter::kIsIterationInvariantRate |
			benchmark::Counter::kInvert
	);
}

BENCHMARK(bm_compress_BC1);
BENCHMARK(bm_compress_BC1A);
BENCHMARK(bm_compress_BC4);
