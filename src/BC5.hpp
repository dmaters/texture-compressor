#pragma once
#include "BC4.hpp"
using namespace texture_compressor;

struct BC5Block {
	BC4Block channel1;
	BC4Block channel2;

	static BC5Block encode(const RG8Block& values);
	static std::array<RG8, 16> decode(const BC5Block& block);
};
