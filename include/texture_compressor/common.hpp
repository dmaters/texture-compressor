#pragma once
#include <array>
#include <cstdint>

namespace texture_compressor {
enum class Format {
	BC1,
	BC1_ALPHA,
	BC4,
	BC5
};

template <typename ChannelType, std::size_t ChannelCount>
using ColorFormat = std::array<ChannelType, ChannelCount>;

using RGBA8 = ColorFormat<uint8_t, 4>;
using RGB8 = ColorFormat<uint8_t, 3>;
using RG8 = ColorFormat<uint8_t, 2>;
using R8 = ColorFormat<uint8_t, 1>;

using BC1 = uint64_t;
using BC4 = uint64_t;
using BC5 = uint64_t[2];

};  // namespace texture_compressor
