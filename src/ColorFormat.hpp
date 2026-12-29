#pragma once

#include <array>
#include <cstdint>
#include <texture_compressor/common.hpp>

using RGB565 = uint16_t;

template <typename ChannelType, std::size_t ChannelCount>
using ColorBlock =
	texture_compressor::ColorFormat<std::array<ChannelType, 16>, ChannelCount>;

using RGBA8Block = ColorBlock<uint8_t, 4>;
using RGB8Block = ColorBlock<uint8_t, 3>;
using RG8Block = ColorBlock<uint8_t, 2>;
using R8Block = ColorBlock<uint8_t, 1>;
