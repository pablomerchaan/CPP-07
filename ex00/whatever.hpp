#ifndef WHATEVER_HPP
# define WHATEVER_HPP

/*
** Function templates: the compiler generates a concrete version of each
** function for every type T it is called with (int, std::string, ...).
** The only requirement on T is that it supports the operations used inside
** (copy construction / assignment for swap, operator< and operator> for
** min / max).
*/

template <typename T>
void	swap(T &a, T &b)
{
	T	tmp = a;

	a = b;
	b = tmp;
}

// Returns the smallest value. If both are equal, (a < b) is false,
// so the second one (b) is returned, as the subject requires.
template <typename T>
T const	&min(T const &a, T const &b)
{
	return (a < b ? a : b);
}

// Returns the greatest value. If both are equal, (a > b) is false,
// so the second one (b) is returned, as the subject requires.
template <typename T>
T const	&max(T const &a, T const &b)
{
	return (a > b ? a : b);
}

#endif
