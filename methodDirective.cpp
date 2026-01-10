#include "blue_prints.hpp"

void	checkMethods(vector<string> &values, char& methods)
{
	size_t	i = 0;
	char	m = 0;


	while (i < values.size())
	{
		if (values[i] == "GET")
			m |= GET;
		else if (values[i] == "POST")
			m |= POST;
		else if (values[i] == "DELETE")
			m |= DELETE;
		else
			throw runtime_error(string("Invalid Method: ") + values[i]);
		i++;
	}
	checkSimilarity(values);
	methods = m;
}
