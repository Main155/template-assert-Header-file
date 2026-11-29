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
	concept is_number = std::is_integral_v<T> || std::is_floating_point_v<T>;
	template <typename T>
	concept is_integral = std::is_integral_v<T>;
	template <typename T>
	/*Must be a number*/
	concept is_float_point = std::is_floating_point_v<T>;
	/* Must bool*/
	template <typename T>
	concept is_bool = std::same_as<std::remove_cv_t<T>, bool>;
	//Must 
	template <typename T>
	concept is_unsigned = std::is_unsigned_v<T>;
	//pointer
	template <typename T>
	concept is_pointer = std::is_pointer_v<std::decay_t<T>>;
	//array
	template <typename T>
	concept is_array = std::is_array_v<std::remove_cvref_t<T>>;
	/* Unbounded array */
	template <typename T>
	concept is_unbounded_array = std::is_array_v<std::remove_cvref_t<T>> &&
		std::extent_v<std::remove_cvref_t<T>> == 0;

	template <typename T>
	concept is_container = requires(T & t)
	{
		typename T::iterator;
		typename T::value_type;
		{ t.begin() } -> std::input_or_output_iterator;
		{ t.end() } -> std::input_or_output_iterator;
		{ t.size() } -> std::same_as<std::size_t>;
		{ t.empty() } -> std::same_as<bool>;
		{ t.clear() } -> std::same_as<void>;

	};
	//=====================================
	template <typename T>
	static void check_isinf_or_isnan(const T& data)
	{
		if (std::isnan(data))
		{
			std::cerr << "[DEBUG] Result is NaN\n";
			throw std::runtime_error(" error : Abnormal result (NaN).");
		}
		if (std::isinf(data))
		{
			std::cerr << "[DEBUG] Product overflowed! Result is INF\n";
			throw std::runtime_error(" error : Abnormal result (INF).");
		}
	}
}