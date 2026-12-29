#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

#include "common.hpp"
namespace texture_compressor {

bool compress(
	std::size_t width,
	std::size_t height,
	Format format,
	void *data,
	void *output,
	uint8_t mipmapLevels = 1
);

void compress_BC1(const std::array<RGBA8, 16> &block, BC1 *output);
void compress_BC1(const std::array<RGB8, 16> &block, BC1 *output);
void compress_BC4(const std::array<R8, 16> &block, BC4 *output);
void compress_BC5(const std::array<RG8, 16> &block, BC5 *output);

};  // namespace texture_compressor
