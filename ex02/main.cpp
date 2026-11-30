#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Array.hpp"

#define MAX_VAL 750

// Prints any Array through its const interface (const operator[] + size()).
template <typename T>
void	printArray(Array<T> const &arr, std::string const &name)
{
	std::cout << name << " (size " << arr.size() << "): ";
	for (unsigned int i = 0; i < arr.size(); i++)
		std::cout << "[" << arr[i] << "] ";
	std::cout << std::endl;
}

static void	testBasics(void)
{
	std::cout << "===== Basic construction =====" << std::endl;
	Array<int>	empty;
	printArray(empty, "empty");

	Array<int>	ints(5);
	printArray(ints, "ints(5), default-initialised");

	int	*a = new int();
	std::cout << "Tip from the subject: *(new int()) = " << *a << std::endl;
	delete a;

	Array<std::string>	strs(3);
	strs[0] = "hello";
	strs[1] = "42";
	strs[2] = "Madrid";
	printArray(strs, "strs");
}

static void	testDeepCopy(void)
{
	std::cout << std::endl << "===== Deep copy =====" << std::endl;
	Array<int>	original(4);
	for (unsigned int i = 0; i < original.size(); i++)
		original[i] = i * 10;

	Array<int>	copy(original);
	Array<int>	assigned;
	assigned = original;

	original[0] = -1;
	copy[1] = -2;
	assigned[2] = -3;

	printArray(original, "original");
	printArray(copy, "copy    ");
	printArray(assigned, "assigned");

	Array<int>	&ref = assigned;
	assigned = ref; // self-assignment must be safe
	printArray(assigned, "assigned after self-assignment");
}

static void	testExceptions(void)
{
	std::cout << std::endl << "===== Out of bounds =====" << std::endl;
	Array<int>	arr(3);
	try
	{
		arr[3] = 42;
		std::cout << "should not be printed" << std::endl;
	}
	catch (std::exception const &e)
	{
		std::cout << "arr[3]: " << e.what() << std::endl;
	}
	try
	{
		arr[-1] = 42; // -1 converts to a huge unsigned int
	}
	catch (std::exception const &e)
	{
		std::cout << "arr[-1]: " << e.what() << std::endl;
	}
	try
	{
		Array<int> const	empty;
		std::cout << empty[0] << std::endl;
	}
	catch (std::exception const &e)
	{
		std::cout << "empty[0] (const): " << e.what() << std::endl;
	}
}

// Classic stress test: compares Array against a raw C array.
static int	testStress(void)
{
	std::cout << std::endl << "===== Stress test (" << MAX_VAL
		<< " random values) =====" << std::endl;
	Array<int>	numbers(MAX_VAL);
	int			*mirror = new int[MAX_VAL];

	std::srand(std::time(NULL));
	for (int i = 0; i < MAX_VAL; i++)
	{
		int const	value = std::rand();
		numbers[i] = value;
		mirror[i] = value;
	}
	{
		Array<int>	tmp = numbers;
		Array<int>	test(tmp);
	}
	for (int i = 0; i < MAX_VAL; i++)
	{
		if (mirror[i] != numbers[i])
		{
			std::cerr << "didn't save the same value!!" << std::endl;
			delete[] mirror;
			return (1);
		}
	}
	std::cout << "All values match" << std::endl;
	delete[] mirror;
	return (0);
}

int	main(void)
{
	testBasics();
	testDeepCopy();
	testExceptions();
	return (testStress());
}
