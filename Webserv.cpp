#include "blue_prints.hpp"

static void	checkBlockServer(int &i, string configFile, vector<Server>& servers)
{
	int	o = 0;
	int	c = 0;
	int	start = 0;
	int	n = 0;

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
		{
			servers[n].conf.fillDirective(start + 1, i - 1, configFile, "server");
			n++;
			break;
		}
		i++;
	}
	if (o != c)
		throw runtime_error("Unexpected  '{}'");
	//cout << configFile[i] << endl;	//!
}

static void	checkBlocks(string configFile, vector<Server>& servers)
{
	int	    i = 0;
	string	str;

	while (configFile[i])
	{
		while (isspace(configFile[i]))
			i++;
		if (!configFile[i])
			break;
		if (configFile.substr(i, 6) == "server")
		{
			i += 6;
			checkBlockServer(i, configFile, servers);
		}
		else
			throw runtime_error("Invalid Block");
		i++;
	}
	cout << "Good\n";	//!
}

WebServer::WebServer() {}

void	WebServer::parseConfigFile(string& configFile)
{
	servers.push_back(Server());
	checkBlocks(configFile, servers);
}
