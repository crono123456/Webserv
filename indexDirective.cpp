#include "blue_prints.hpp"

void	fillArrayIndex(vector<string>& arr, vector<string>& values)
{
	size_t i = 0;

	while (i < values.size())
	{
		arr.push_back(values[i]);
		i++;
	}
}
