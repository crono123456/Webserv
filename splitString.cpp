#include "blue_prints.hpp"

void	splitStr(string str, vector<string>& values)
{
	std::stringstream	s(str);
	string				word;

	while (s >> word)
		values.push_back(word);
	s.str("");
}

void	splitWithSep(string str, vector<string>& values, string seperator)
{
	int		end = str.find(seperator);
	string	s;

	while (end != -1)
	{
		s = str.substr(0, end);
		if (!s.empty())
			values.push_back(s);
		str.erase(str.begin(), str.begin() + end + 1);
		end = str.find(seperator);
	}
	s = str.substr(0, end);
	if (!s.empty())
		values.push_back(s);
	//{
	//	size_t j = 0;

	//	while (j < values.size())
	//	{
	//		LOG(values[j]);
	//		j++;
	//	}
	//}
}