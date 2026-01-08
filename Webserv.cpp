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
			Block	serverBlock;

			checkBlockServer(i + 6, configFile);
			serverBlock.parseBlock(configFile, i, values, servers);
			if (!serverBlock.conf.IP.size())
			{
				serverBlock.conf.IP.push_back(0);
				serverBlock.conf.PORT.push_back(80);
			}
			servers.push_back(serverBlock);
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
	string	parseMssg[] = {
		"\033[96m================ PARSING STATUS ================\033[0m\n",
		"\033[96m------------------------------------------------\033[0m\n",
		"\033[1;32m                 RESULT: SUCCESS              \033[0m\n",
		"\033[96m================================================\033[0m\n\n\n",
	};
	cout << parseMssg[0];
	checkBlocks(configFile, servers);
	cout << parseMssg[1];
	cout << parseMssg[2];
	cout << parseMssg[3];



	//{
	//	size_t	j = 0;
	//	size_t	len = servers.back().conf.locations.size();

	//	cout << "\033[33m================ DEBUG ================\033[0m\n";

	//	while (j < len)
	//	{
	//		cout << "Way Point: " << servers.back().conf.locations[j].wayPoint << endl;
	//		cout << "index of location: " << servers.back().conf.locations[j].conf.index[0] << endl;
	//		//cout << "IP: " << servers[j].conf.IP[0] << " PORT: " << servers[j].conf.PORT[0] << endl;
	//		j++;
	//	}
	//	cout << "\033[33m=======================================\033[0m\n";
	//}

}
