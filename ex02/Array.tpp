#ifndef ARRAY_TPP
# define ARRAY_TPP

# include "Array.hpp"

// Empty array: no allocation at all.
template <typename T>
Array<T>::Array(void) : _data(NULL), _size(0)
{
}

// new T[n]() -> the "()" value-initialises every element:
// ints become 0, pointers NULL, classes use their default constructor.
// Without "()", an int array would contain garbage.
template <typename T>
Array<T>::Array(unsigned int n) : _data(NULL), _size(n)
{
	if (n > 0)
		_data = new T[n]();
}

// Deep copy: allocate our own buffer and copy every element,
// so modifying one array never affects the other.
template <typename T>
Array<T>::Array(Array const &other) : _data(NULL), _size(other._size)
{
	if (_size > 0)
	{
		_data = new T[_size]();
		for (unsigned int i = 0; i < _size; i++)
			_data[i] = other._data[i];
	}
}

// Deep copy as well. The new buffer is built BEFORE the old one is freed:
// if new[] or a copy throws, *this is left untouched.
template <typename T>
Array<T>	&Array<T>::operator=(Array const &other)
{
	if (this != &other)
	{
		T	*newData = NULL;

		if (other._size > 0)
		{
			newData = new T[other._size]();
			try
			{
				for (unsigned int i = 0; i < other._size; i++)
					newData[i] = other._data[i];
			}
			catch (...)
			{
				delete[] newData;
				throw ;
			}
		}
		delete[] _data;
		_data = newData;
		_size = other._size;
	}
	return (*this);
}

template <typename T>
Array<T>::~Array(void)
{
	delete[] _data;
}

// Non-const version: used on modifiable arrays, allows arr[i] = x.
template <typename T>
T	&Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

// Const version: used on const arrays, read-only access.
template <typename T>
T const	&Array<T>::operator[](unsigned int index) const
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
unsigned int	Array<T>::size(void) const
{
	return (_size);
}

template <typename T>
const char	*Array<T>::OutOfBoundsException::what(void) const throw()
{
	return ("Array: index out of bounds");
}

#endif
