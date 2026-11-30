#include <iostream>
#include <string>
#include "iter.hpp"

// Function template taking a const reference: works on const and non-const
// arrays. We pass it instantiated: print<int>, print<std::string>...
template <typename T>
void	print(T const &x)
{
	std::cout << "[" << x << "] ";
}

// Function template taking a non-const reference: modifies the elements.
template <typename T>
void	increment(T &x)
{
	x++;
}

// Plain (non-template) functions also work.
void	toUpper(std::string &s)
{
	for (std::size_t i = 0; i < s.length(); i++)
		if (s[i] >= 'a' && s[i] <= 'z')
			s[i] = s[i] - 'a' + 'A';
}

int	main(void)
{
	std::cout << "--- int array (non-const) ---" << std::endl;
	int	nums[] = {0, 1, 2, 3, 4};
	::iter(nums, 5, print<int>);
	std::cout << std::endl;
	::iter(nums, 5, increment<int>);
	::iter(nums, 5, print<int>);
	std::cout << std::endl;

	std::cout << "--- const int array ---" << std::endl;
	int const	cnums[] = {10, 20, 30};
	::iter(cnums, 3, print<int>);
	std::cout << std::endl;
	// ::iter(cnums, 3, increment<int>); // does not compile: elements are const

	std::cout << "--- std::string array ---" << std::endl;
	std::string	words[] = {"hello", "templates", "world"};
	::iter(words, 3, print<std::string>);
	std::cout << std::endl;
	::iter(words, 3, toUpper);
	::iter(words, 3, print<std::string>);
	std::cout << std::endl;

	std::cout << "--- double array ---" << std::endl;
	double	d[] = {1.5, 2.5, 3.5};
	::iter(d, 3, increment<double>);
	::iter(d, 3, print<double>);
	std::cout << std::endl;

	std::cout << "--- empty length / NULL array ---" << std::endl;
	::iter(nums, 0, print<int>);
	::iter(static_cast<int *>(NULL), 5, print<int>);
	std::cout << "(nothing printed, no crash)" << std::endl;

	return (0);
}
