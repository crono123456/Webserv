#include "blue_prints.hpp"

bool	strIsDigit(string& str)
{
	size_t i = 0;
	
	while (str[i])
	{
		if (!isdigit(str[i]))
			return false;
		i++;
	}
	return true;
}
