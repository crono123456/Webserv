#include "blue_prints.hpp"

static void	checkBlockServer(int i, string configFile)
{
	int	o = 0;
	int	c = 0;
	int	start = 0;

	while (isspace(configFile[i]))
		i++;
	if (configFile[i] != '{')
		throw runtime_error("Must be '{'");
	if (configFile[i] == '{')
		start = i;
	while (configFile[i])
	{
		if (configFile[i] == '{')
			o++;
		else if (configFile[i] == '}')
			c++;
		if (o == c)
			return ;
		i++;
	}
	if (o != c)
		throw runtime_error("Unexpected  '{}'");
}

static void	checkBlocks(string configFile, vector<Block>& servers)
{
	vector<string>	values;
	int				i = 0;
	int				n = 0;

	while (configFile[i])
	{
		while (isspace(configFile[i]))
			i++;
		if (!configFile[i])
			break;
		if (!n && configFile.substr(i, 6) == "server")
		{
			checkBlockServer(i + 6, configFile);
			servers[servers.size() - 1].parseBlock(configFile, i, values, servers);
			n = 1;
		}
		else
			throw runtime_error("Invalid Block");
		i++;
	}
}

WebServer::WebServer() {}

void	WebServer::parseConfigFile(string& configFile)
{
	servers.push_back(Block());
	checkBlocks(configFile, servers);
	//{
	//	size_t j = 0;
	//	cout << "size of servers: " << servers.size() << endl;
	//	while (j < servers.size())
	//	{
	//		LOG(servers[j].wayPoint);
	//		j++;
	//	}
	//}

}
