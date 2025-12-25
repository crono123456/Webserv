#include "blue_prints.hpp"

static int	checkBlockServer(int &i, string configFile, vector<Server>& servers)
{
	int	o = 0;
	int	c = 0;
	int	start = 0;
	int	n = 0;

	while (isspace(configFile[i]))
		i++;
	if (configFile[i] != '{')
		return (cerr << "Must be '{'\n", 0);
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
			if (!servers[n].conf.fillDirective(start + 1, i-1, configFile))
				return 0;
			n++;
			break;
		}
		i++;
	}
	if (o != c)
		return (cerr << "Unexpected  '{}'\n", 0);
	//cout << configFile[i] << endl;	//!
	return 1;
}

static int	checkBlocks(string configFile, vector<Server>& servers)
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
			if (!checkBlockServer(i, configFile, servers))
				return (0);
		}
		else
			return (cerr << "Invalid Block\n", 0);
		i++;
	}
	cout << "Good\n";	//!
	return 1;
}



WebServer::WebServer(string &configFile)
{
	size_t	findIndexServer;
	size_t	i = 0;

	servers.push_back(Server());
	checkBlocks(configFile, servers);	//! if Fail return 0
	findIndexServer = configFile.find("server");
	//if (findIndexServer == -1UL)
	//	cout << "Server Not Found\n";	//!	Print Error & Out
	i += findIndexServer + 6;
	//cout << "[" << configFile[i] << "]" << std::endl;

	//while (configFile[i])
	//{
	//	if (isspace(configFile[i]))
	//		i++;
	//	if (configFile[i] == '{') { cout << "good\n"; break; }
	//	else { cout << "\'{\'not found\n"; break; }
	//	i++;
	//}
}
