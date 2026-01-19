#include "blue_prints.hpp"

void	fillVector(vector<string>& arr, vector<string>& values, string &nameBlock)
{
	size_t i = 0;

	if (nameBlock == "location")
		arr.clear();
	checkSimilarity(values);
	while (i < values.size())
	{
		arr.push_back(values[i]);
		i++;
	}
}
