#pragma once

#include <cstdint>
#include <cmath>
#include <chrono>
#include <ctime>
#include <thread>
#include <functional>
#include "libtools.h"

namespace lib
{
	inline uint64_t seed()
	{
		uint64_t seed_ = 0;

		seed_ ^= static_cast<uint64_t>(std::time(nullptr));
		auto now = std::chrono::high_resolution_clock::now();
		seed_ ^= static_cast<uint64_t>(
			std::chrono::duration_cast<std::chrono::nanoseconds>(
				now.time_since_epoch()).count());

		static thread_local uint64_t tl_counter = 0;
		seed_ ^= ++tl_counter;

		seed_ ^= std::hash<std::thread::id>{}(std::this_thread::get_id());

		seed_ ^= reinterpret_cast<uint64_t>(&seed_);

		// SplitMix64 finalizer
		seed_ ^= seed_ >> 33;
		seed_ *= 0xff51afd7ed558ccd;
		seed_ ^= seed_ >> 33;
		seed_ *= 0xc4ceb9fe1a85ec53;
		seed_ ^= seed_ >> 33;

		return seed_ ? seed_ : 1;
	}
	template <lib::is_unsigned T>
	class gen_xoshiro256pp
	{
	private:
		uint64_t original[4];

		uint64_t next()
		{
			uint64_t *s = original;

			/* mix */ 
			uint64_t result = ((s[0] + s[3]) << 23 | (s[0] + s[3]) >> (64 - 23)) + s[0];
			uint64_t t = s[1] << 17; // Move to 17 digits

			/* Linear stirring */
			s[2] ^= s[0];
			s[3] ^= s[1];
			s[1] ^= s[2];
			s[0] ^= s[3];

			/* mix */
			s[2] ^= t;
			s[3] = (s[3] << 45) | (s[3] >> (64 - 45));
			// return result
			return result;
		}
	public:
		explicit gen_xoshiro256pp(T n_ = static_cast<T>(seed())) /* seed */
		{
			uint64_t z = static_cast<uint64_t>(n_);
			for (size_t i = 0; i < 4; ++i)
			{
			    z += 0x9e3779b97f4a7c15;/* Golden Ratio */
				uint64_t t = z;
				/* Mix */
				t = (t ^(t >> 30)) * 0xbf58476d1ce4e5b9;
				t = (t ^(t >> 27)) * 0x94d049bb133111eb;
				original[i] = t ^ (t >> 31);
			}
			if ((original[0] | original[1] | original[2] | original[3]) == 0) { original[0] = 1; }
		}

		uint64_t get_number()
		{
			return next();
		}
		long double uniform01()
		{
			return (next() >> 11) * (1.0L / (1ULL << 53));
		}
	};

	template <lib::is_unsigned T>
	class ran_xoshiro256pp
	{
	private:

		gen_xoshiro256pp<T> rng;
		static uint64_t int128_xoshiro256pp(uint64_t a, uint64_t b)
		{
			uint64_t a_lo = a & 0xFFFFFFFF;
			uint64_t a_hi = a >> 32;
			uint64_t b_lo = b & 0xFFFFFFFF;
			uint64_t b_hi = b >> 32;

			uint64_t lo_lo = a_lo * b_lo;
			uint64_t hi_lo = a_hi * b_lo;
			uint64_t lo_hi = a_lo * b_hi;
			uint64_t hi_hi = a_hi * b_hi;

			uint64_t mid1 = hi_lo + (lo_lo >> 32);
			uint64_t mid2 = lo_hi + (mid1 & 0xFFFFFFFF);

			return hi_hi + (mid1 >> 32) + (mid2 >> 32);
		}
	public:
		ran_xoshiro256pp(T seed_ =  static_cast<T>(seed())) : rng(seed_)  {} //seed
		int64_t operator()( uint64_t a, uint64_t b)
		{
			if (a == b) { return a; }
			if (a > b) { uint64_t tmp = a; a = b; b = tmp; }
			uint64_t x = rng.get_number();
			uint64_t range = b - a + 1;
			if (range == 0) { return a; }
			return a + (int128_xoshiro256pp(x, range) % range);
		}
	};
}