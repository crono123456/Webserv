#include "blue_prints.hpp"

bool	strIsSpace(string& str)
{
	size_t i = 0;
	
	while (str[i])
	{
		if (isspace(str[i]))
			return true;
		i++;
	}
	return false;
}
