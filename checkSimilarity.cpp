#include "blue_prints.hpp"

//void	checkSimilarity(vector<string> v1, vector<string> v2)
//{
//	size_t j = 0;

//	if (v1.size() == 1)
//		return ;
//	while (j < v1.size())
//	{
//		if ((v1[j] == v1[j + 1]) && (v2[j] == v2[j + 1]))
//			throw runtime_error("Error: There are similarities");
//		j++;
//	}
//}

//void	checkSimilarity(vector<int> v1, vector<string> v2)
//{
//	size_t j = 0;

//	if (v1.size() == 1)
//		return ;
//	while (j < v1.size())
//	{
//		if ((v1[j] == v1[j + 1]) && (v2[j] == v2[j + 1]))
//			throw runtime_error("Error: There are similarities");
//		j++;
//	}
//}

void	checkSimilarity(vector<int> v1, vector<int> v2)
{
	size_t	j;
	size_t	i;

	if (v1.size() == 1)
		return ;

	j = 0;
	while (j < v1.size())
	{
		i = j + 1;
		while (i < v1.size())
		{
			if ((v1[j] == v1[i]) && (v2[j] == v2[i]))
				throw runtime_error("Error: There are similarities");
			i++;
		}
		j++;
	}
}
