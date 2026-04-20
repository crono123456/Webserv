#include "blue_prints.hpp"

static void	checkBlockServer(int i, string configFile)
{
	int	o = 0;
	int	c = 0;

	while (isspace(configFile[i]))
		i++;
	if (configFile[i] != '{')
		throw runtime_error("Must be '{'");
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
	size_t			i = 0;
	int				n = 0;

	while (i < configFile.size())
	{
		while (isspace(configFile[i]))
			i++;
		if (i >= configFile.size())
			break;
		if (!n && configFile.substr(i, 6) == "server")
		{
			Block	serverBlock;

			checkBlockServer(i + 6, configFile);
			serverBlock.parseBlock(configFile, i, values, servers);
			if (!serverBlock.conf.IP.size())
			{
				serverBlock.conf.IP.push_back(0);
				serverBlock.conf.PORT.push_back(htons(8000));
			}
			servers.push_back(serverBlock);
			n = 1;
		}
		else
			throw runtime_error("Must contain only a server block");
		i++;
	}
	if (!n)
		throw runtime_error("Server block does not exist");
}

WebServer::WebServer() {}

void	WebServer::parseConfigFile(string& configFile)
{
	//string	parseMssg[] = {
	//	"\033[96m================ PARSING STATUS ================\033[0m\n",
	//	"\033[96m------------------------------------------------\033[0m\n",
	//	"\033[1;32m                 RESULT: SUCCESS              \033[0m\n",
	//	"\033[96m================================================\033[0m\n\n\n",
	//};
	//cout << parseMssg[0];
	checkBlocks(configFile, servers);
	//cout << parseMssg[1];
	//cout << parseMssg[2];
	//cout << parseMssg[3];


	//#------DEBUG---------------------------------

	// {
	// 	size_t	i = 0;
	// 	size_t	len = servers.size();

	// 	cout << "\033[33m================ DEBUG ================\033[0m\n";

	// 	while (i < len)
	// 	{
	// 		 cout << "-----------------------Way Point: " << servers[i].wayPoint << endl;
	//		 cout << "index: " << servers[i].conf.index[0] << endl;
	//		 cout << "root: " << servers[i].conf.root << endl;
	//		 cout << "uploadDir: " << servers[i].conf.uploadDir << endl;
	//		 cout << "error-page: " << servers[i].conf.errorPage[200] << endl;
	// 		// size_t	j = 0;
	// 		// while (j < servers[i].conf.index.size())
	// 		// {
	// 		// 	cout << "index: " << servers[i].conf.index[j] << endl;
	// 		// 	j++;
	// 		// }
	// 		//cout << "client_header_buffer_size: " << servers.back().conf.client_header_buffer_size << endl;
	// 		//cout << "large_client_header_buffers: " << servers.back().conf.large_client_header_buffers << endl;
	// 		i++;
	// 	}
	// 	cout << "\033[33m=======================================\033[0m\n";
	// }

}
