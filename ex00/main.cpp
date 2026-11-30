#include <iostream>
#include <string>
#include "whatever.hpp"

int	main(void)
{
	// --- Test from the subject ---
	int a = 2;
	int b = 3;

	::swap(a, b);
	std::cout << "a = " << a << ", b = " << b << std::endl;
	std::cout << "min( a, b ) = " << ::min(a, b) << std::endl;
	std::cout << "max( a, b ) = " << ::max(a, b) << std::endl;

	std::string c = "chaine1";
	std::string d = "chaine2";

	::swap(c, d);
	std::cout << "c = " << c << ", d = " << d << std::endl;
	std::cout << "min( c, d ) = " << ::min(c, d) << std::endl;
	std::cout << "max( c, d ) = " << ::max(c, d) << std::endl;

	// --- Extra: when values are equal, the SECOND one must be returned ---
	std::cout << std::endl << "--- equal values ---" << std::endl;
	int x = 42;
	int y = 42;
	std::cout << "&x = " << &x << ", &y = " << &y << std::endl;
	std::cout << "&min(x, y) = " << &::min(x, y) << " (should be &y)" << std::endl;
	std::cout << "&max(x, y) = " << &::max(x, y) << " (should be &y)" << std::endl;

	// --- Extra: another type (double) ---
	std::cout << std::endl << "--- doubles ---" << std::endl;
	double e = 1.5;
	double f = -4.25;
	::swap(e, f);
	std::cout << "e = " << e << ", f = " << f << std::endl;
	std::cout << "min( e, f ) = " << ::min(e, f) << std::endl;
	std::cout << "max( e, f ) = " << ::max(e, f) << std::endl;

	return (0);
}
