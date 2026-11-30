#ifndef ARRAY_HPP
# define ARRAY_HPP

# include <exception>

/*
** Class template Array<T>: a fixed-size array that owns its memory,
** allocated with new[], and that checks bounds on every access.
** Declarations live here; implementations live in Array.tpp, which is
** included at the bottom. A template must be visible in full wherever it
** is used, so its "implementation file" cannot be compiled separately
** like a normal .cpp.
*/

template <typename T>
class Array
{
	private:
		T				*_data;
		unsigned int	_size;

	public:
		Array(void);
		Array(unsigned int n);
		Array(Array const &other);
		Array	&operator=(Array const &other);
		~Array(void);

		T			&operator[](unsigned int index);
		T const		&operator[](unsigned int index) const;

		unsigned int	size(void) const;

		class OutOfBoundsException : public std::exception
		{
			public:
				virtual const char	*what(void) const throw();
		};
};

# include "Array.tpp"

#endif
