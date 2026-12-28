#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <texture_compressor/compression.hpp>
#include <texture_compressor/utils.hpp>
#include <vector>

constexpr std::size_t Width = 2048;
constexpr std::size_t Height = 2048;
constexpr std::size_t TexelCount = Width * Height;

struct BMData {
	std::vector<uint8_t> image;
	std::vector<uint8_t> output;
};

static BMData getData(texture_compressor::Format format, std::size_t channels) {
	std::size_t outputBytes = texture_compressor::query_size(
		Width, Height, texture_compressor::Format::BC1_ALPHA
	);
	auto image = std::vector<uint8_t>(TexelCount * channels);
	for (std::size_t i = 0; i < image.size(); ++i) {
		image[i] = static_cast<uint8_t>(i * 37u + i / 11u);
	}

	return BMData { std::move(image), std::vector<uint8_t>(outputBytes) };
}

static void bm_compress_BC1A(benchmark::State& state) {
	auto [image, output] = getData(texture_compressor::Format::BC1_ALPHA, 4);

	for (auto _ : state) {
		texture_compressor::compress(
			Width,
			Height,
			texture_compressor::Format::BC1_ALPHA,
			image.data(),
			output.data()
		);
		benchmark::ClobberMemory();
	}

	state.SetBytesProcessed(
		state.iterations() * static_cast<int64_t>(TexelCount * 4)
	);
}

static void bm_compress_BC1(benchmark::State& state) {
	auto [image, output] = getData(texture_compressor::Format::BC1, 3);

	for (auto _ : state) {
		texture_compressor::compress(
			Width,
			Height,
			texture_compressor::Format::BC1,
			image.data(),
			output.data()
		);
		benchmark::ClobberMemory();
	}

	state.SetBytesProcessed(
		state.iterations() * static_cast<int64_t>(TexelCount * 3)
	);
}
static void bm_compress_BC4(benchmark::State& state) {
	auto [image, output] = getData(texture_compressor::Format::BC4, 1);

	for (auto _ : state) {
		texture_compressor::compress(
			Width,
			Height,
			texture_compressor::Format::BC4,
			image.data(),
			output.data()
		);
		benchmark::ClobberMemory();
	}

	state.SetBytesProcessed(
		state.iterations() * static_cast<int64_t>(TexelCount * 1)
	);
}
BENCHMARK(bm_compress_BC1);
BENCHMARK(bm_compress_BC1A);
BENCHMARK(bm_compress_BC4);
