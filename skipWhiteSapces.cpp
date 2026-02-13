#include "blue_prints.hpp"

void	skipWhiteSpaces(string& str)
{
	size_t i = 0;
	size_t j = str.size() - 1;

	
	while (isspace(str[i]))
		i++;
	while (isspace(str[j]))
		j--;
	str = str.substr(i, j - i + 1);
}
