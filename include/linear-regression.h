/* 
*  @Main155 *** 2026:11:21
*  environment:
*       - Compilers that support C++20
*/
#pragma once

#include <vector>
#include <exception>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include "libtools.h"

namespace lib
{
	namespace math
	{
		/* Matrix  */
		template <lib::number T> // -> libtools.h *
		class  matrix
		{
		private:
			size_t x; //  rows
			size_t y; //  cols
			std::vector<T> data; // Number of Matrix 

			void check_matrix(size_t i, size_t j) const
			{
				if (i >= x || j >= y)
				{  // Out of matrix range
					throw std::out_of_range("error :  Matrix index out of range ");
				}
			}
		public :
			/*   x * y = data ; Initialized as 0  */
			matrix(size_t x_, size_t y_) :
				x(x_), y(y_), data(x_* y_ , T{}) { }  //data == 0;

			/* Have data */
			matrix(size_t x_, size_t y_, std::vector<T> data_) :
				x(x_), y(y_), data(std::move(data_)) 
			{
				if (data.empty() || data.size() != x * y)
				{                   //Data mismatch or no parameters 
					throw std::invalid_argument("error : Data size mismatch && No data ...");
				}
			}
			//-------------------------------
			/*  Access data */
			T & operator()(size_t xx, size_t yy)
			{
				check_matrix(xx, yy); //check
				return data[xx * y + yy]; //Return visit data
			}
			const T& operator()(size_t xx, size_t yy) const
			{  
				check_matrix(xx, yy);
				return data[xx * y + yy];
			} //Access
			//-------------------------------
			/* Matrix size */
			size_t rows() const { return x; }
			size_t cols() const { return y; }
			size_t size() const { return data.size(); }
			//------------------------------
			/* Matrix data return */
			const std::vector<T> & matrix_data() const { return data; }
			//------------------------------
			/* Matrix transpose */
			matrix<T> transpose() const
			{
				matrix<T> result(y , x);
				for (size_t i = 0; i < x; ++i)
				{
					for (size_t j = 0; j < y; ++j)
					{  //transpose 
						result(j, i) = (*this)(i, j);
					}
				}  
				return result;
			}
			/* multiplication */
			matrix<T> operator*(const matrix<T>& other) const
			{
				if (this->y != other.x)
				{
					throw std::invalid_argument("error [ operator* ] : cols/rows mismatch");
				}

				matrix<T> result(this->x, other.y);

				for (size_t i = 0; i < this->x; ++i)
				{
					for (size_t j = 0; j < other.y; ++j)
					{
						T sum = T{};
						for (size_t k = 0; k < this->y; ++k)
						{
							sum += (*this)(i, k) * other(k, j);
						}
						result(i, j) = sum;
					}
				}
				return result;
			}
			/* Intersection */
			matrix<T> operator&(const matrix<T>& other) const
			{
				if (this->x != other.x || this->y != other.y)
				{
					throw std::invalid_argument("error [ operator& ] : matrix dimensions must match");
				}

				matrix<T> result(this->x, this->y);

				for (size_t i = 0; i < data.size(); ++i)
				{
					if constexpr (lib::is_bool<T>)
					{
						result.data[i] = data[i] && other.data[i];
					}
					else if constexpr (lib::number<T>)
					{
						result.data[i] = (data[i] < other.data[i]) ? data[i] : other.data[i];
					}
					else
					{
						static_assert(lib::is_bool<T> || lib::number<T>,
							"operator& only supports bool, integral, and floating-point types");
					}
				}
				return result;
			}

			matrix<T> direct_sum(const matrix<T>& other) const
			{
				matrix<T> result(this->x + other.x, this->y + other.y);

				// fill A
				for (size_t i = 0; i < this->x; ++i)
				{
					for (size_t j = 0; j < this->y; ++j) 
					{
						result.data[i * (this->y + other.y) + j] = data[i * this->y + j];
					}
				}

				/* fill B*/
				for (size_t i = 0; i < other.x; ++i)
				{
					for (size_t j = 0; j < other.y; ++j)
					{
						result(this->x + i, this->y + j) = other(i, j);
					}
				}
				return result;
			}
			matrix<T> union_rows(const matrix<T>& other) const
			{
				if (this->y != other.y)
					throw std::invalid_argument("union_rows: column count mismatch");

				matrix<T> result(this->x + other.x, this->y);

				// Copy current matrix data
				for (size_t i = 0; i < this->x; ++i)
				{
					for (size_t j = 0; j < this->y; ++j)
					{
						result(i, j) = (*this)(i, j);
					}
				}
				// Append another matrix
				for (size_t i = 0; i < other.x; ++i)
				{
					for (size_t j = 0; j < other.y; ++j)
					{
						result(this->x + i, j) = other(i, j);
					}
				}

				return result;
			}

			/* Column union (horizontal concatenation, requires the same number of rows) */
			matrix<T> union_cols(const matrix<T>& other) const
			{
				if (this->x != other.x)
					throw std::invalid_argument("union_cols: row count mismatch");

				matrix<T> result(this->x, this->y + other.y);

				for (size_t i = 0; i < this->x; ++i)
				{
					for (size_t j = 0; j < this->y; ++j)
					{
						result(i, j) = (*this)(i, j);
					}
					for (size_t j = 0; j < other.y; ++j)
					{
						result(i, this->y + j) = other(i, j);
					}
				}

				return result;
			}

			bool operator==(const matrix<T>& other) const
			{
				if (this->x != other.x || this->y != other.y) { return false; }
				for (size_t i = 0; i < data.size(); ++i)
				{
					if (data[i] != other.data[i]) { return false; }
				}
				return true;
			}
			/* + */
			matrix<T> operator+(const matrix<T>& other) const
			{
				if (this->x != other.x || this->y != other.y)
				{
					throw std::invalid_argument("error [ operator+ ] : matrix dimensions must match");
				}

				matrix<T> result(this->x, this->y);
				for (size_t i = 0; i < data.size(); ++i)
				{
					result.data[i] = data[i] + other.data[i];
				}
				return result;
			}

			/* Compound addition (in-place) */
			matrix<T>& operator+=(const matrix<T>& other)
			{
				if (this->x != other.x || this->y != other.y)
				{
					throw std::invalid_argument("error [ operator+= ] : matrix dimensions must match");
				}

				for (size_t i = 0; i < data.size(); ++i)
				{
					data[i] += other.data[i];
				}
				return *this;
			}
		};


		//*********************
		//Process
		template <lib::number T>
		std::vector<T> solve_linear(const matrix<T>& MX,const std::vector<T>& b)
		{
			/* check */
			static_assert(lib::float_point<T>,
				"solve_linear requires floating-point type (int will lose precision)");
			size_t n = MX.rows(); //rows
			if (MX.cols() != n)
			{         //Square matrix = number of rows = number of columns
				throw std::invalid_argument("error [ solve_linear ] : A must be square");
			}
			if (b.size() != n)
			{        //Check the length
				throw std::invalid_argument("error [ solve_linear ] : b size mismatch");
			}
			//************
			//Construct a broad matrix
			std::vector<std::vector<T>> aug(n, std::vector<T>(n + 1, T{}));
			//Write to 2D array processing
			for (size_t i = 0; i < n; ++i)
			{
				for (size_t j = 0 ; j < n; ++j)
				{  //Access matrix
					aug[i][j] = MX(i, j);
				}//Access vector
				aug[i][n] = b[i];
			}
			/*Begin  Elimination */
			for (size_t col = 0;col < n;++col)
			{
				//Find the row with the maximum absolute value starting from row `col` in column `col`.
				size_t elimina = col;
				for (size_t row = col + 1; row < n;++row)
				{
					if (std::abs(aug[row][col]) > std::abs(aug[elimina][col]))
					{//Assignment
						elimina = row;
					}
				}

				/* check */
				if (std::abs(aug[elimina][col]) < T(1e-12))
				{          //Too small -> error
					throw std::runtime_error("error [ solve_linear ] : matrix is singular or nearly singular");
				}
				if (elimina != col)
				{  //Swap rows
					std::swap(aug[col], aug[elimina]);
				}
				//******************
				for (size_t row = col + 1; row < n;++row)
				{   //Eliminate to zero
					T f = aug[row][col] / aug[col][col];
					for (size_t j = col; j <= n; ++j)
					{ 
						aug[row][j] -= f * aug[col][j];
					}
				}
			}
			/* Bring back */
			std::vector<T> x(n, T{});
			if (n == 0) 
				{  throw std::invalid_argument("error [ solve_linear ] : matrix size cannot be 0"); }
			for (size_t i = n ; i-- > 0; )
			{

				T sum = T{};
				for (size_t j = i + 1; j < n; ++j) 
				{
					sum += aug[i][j] * x[j];
				}
				x[i] = (aug[i][n] - sum) / aug[i][i];
			}
			return x;
		}
	}
}