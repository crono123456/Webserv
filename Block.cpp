#include "blue_prints.hpp"

void	Block::parseBlock(string& configFile, int& start, vector<string>& values, vector<Block>& servers)
{
	size_t	f = configFile.find('{', start);
	string	nameBlock = configFile.substr(start, f - start);
	int		o = 0;
	int		c = 0;

	values.clear();
	splitStr(nameBlock, values);
	if (values[0] != "server")
	{
		if (values.size() != 2)
			throw runtime_error("Error: Must be " + values[0] + " one way point");
		this->wayPoint = values[1];
		if (values[0] == "host")
			checkSimilarity(servers, this->wayPoint, values[0]);
		else
			checkSimilarity(conf.locations, this->wayPoint, values[0]);

	}
	start = f + 1;
	while (configFile[f])
	{
		if (configFile[f] == '{')
			o++;
		else if (configFile[f] == '}')
			c++;
		if (o == c)
		{
			if (values[0] == "location")
				this->conf.fillDirective(start, f-1, configFile, values[0], servers);
			else
				servers[servers.size() - 1].conf.fillDirective(start, f - 1, configFile, values[0], servers);
			start = f + 1;
			return ;
		}
		f++;
	}
}

Block::Block() {}