#ifndef ITER_HPP
# define ITER_HPP

# include <cstddef>

/*
** iter(array, length, f) calls f on every element of the array.
**
** - T is deduced from the array. If the array is const (e.g. `const int[]`),
**   T becomes `const int`, so the elements can only be read: this is how
**   the same template supports both const and non-const arrays.
** - F is deduced from the function passed. It can be a plain function, an
**   instantiated function template (print<int>), and it may take its
**   argument by reference or by const reference.
**   If f takes a non-const reference but the array is const, it simply does
**   not compile, which is exactly the protection we want.
*/

template <typename T, typename F>
void	iter(T *array, std::size_t const length, F f)
{
	if (array == NULL)
		return ;
	for (std::size_t i = 0; i < length; i++)
		f(array[i]);
}

#endif
