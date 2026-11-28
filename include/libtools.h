/*
*  @Main155 **** 2026:11:20 *
* 
* environment:
*       - Compilers that support C++20
*/
#pragma once

#include <concepts>
#include <type_traits>
#include <chrono>
#include <iostream>
#include <cmath>

namespace lib
{
	//====================================
	struct jtime
	{
	private:
		std::chrono::high_resolution_clock::time_point start;
	public:
		jtime() : start(std::chrono::high_resolution_clock::now()) {} //Start time
		~jtime()
		{   //Destructor automatically closes.
			auto end = std::chrono::high_resolution_clock::now();   //Now
			/* time taken */
			auto ms = std::chrono::duration_cast<std::chrono::milliseconds> (end - start);
			std::cout << "time-consuming : " << ms << '\n';
		}
		/* Prevent copying */
		jtime(const jtime&) = delete;
		jtime operator = (const jtime&) = delete;
	};

	//=====================================
	template <typename T>
	/*Must be a number(必须为数字)*/
	concept number = std::is_arithmetic_v<T>;
	template <typename T>
	/*Must be a number*/
	concept is_float_point = std::is_floating_point_v<T>;
	/* Must bool*/
	template <typename T>
	concept is_bool = std::same_as<std::remove_cv<T>, bool>;
	//=====================================
	template <typename T>
	static void check_isinf_or_isnan(const T& data)
	{
		if (std::isinf(data))
		{
			std::cerr << "[DEBUG] Product overflowed! Result is INF\n";
		}
		if (std::isinf(data) || std::isnan(data))//Check for overflow &&  underflow(检查是否溢出&&溢下)
		{
			throw std::runtime_error(" error : Abnormal result .");
		}
	}
}
