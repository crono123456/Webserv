#include "blue_prints.hpp"

//void	Location::checkWayPoint(string& configFile, int& start, vector<string>& values)
//{
//	size_t	f = configFile.find('{', start);
//	string	nameBlock = configFile.substr(start, f - start);
//	int		o = 0;
//	int		c = 0;

//	values.clear();
//	splitStr(nameBlock, values);
//	if (values.size() != 2)
//		throw runtime_error("Error: Must be one way ponit");
//	this->wayPoint = values[0];
//	start = f + 1;
//	while (configFile[f])
//	{
//		if (configFile[f] == '{')
//			o++;
//		else if (configFile[f] == '}')
//			c++;
//		if (o == c)
//		{
//			this->conf.fillDirective(start, f-1, configFile, "location");
//			start = f + 1;
//			return ;
//		}
//		f++;
//	}
//}

void	Location::parseLocationBlock(string& configFile, int& start, vector<string>& values)
{
	size_t	f = configFile.find('{', start);
	string	nameBlock = configFile.substr(start, f - start);
	int		o = 0;
	int		c = 0;

	values.clear();
	splitStr(nameBlock, values);
	if (values.size() != 2)
		throw runtime_error("Error: Must be one way ponit");
	this->wayPoint = values[0];
	start = f + 1;
	while (configFile[f])
	{
		if (configFile[f] == '{')
			o++;
		else if (configFile[f] == '}')
			c++;
		if (o == c)
		{
			this->conf.fillDirective(start, f-1, configFile, "location");
			start = f + 1;
			return ;
		}
		f++;
	}
}

Location::Location() {}