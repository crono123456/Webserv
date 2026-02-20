#include "multiplexing.hpp"

int	creatSocketServer()
{
	int			fdSocket;
	sockaddr_in	addr;

	fdSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (fdSocket < 0)
		return (std::cerr << "Error in socket()\n", -1);
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(8080);
	if (bind(fdSocket, (struct sockaddr *)&addr, sizeof(addr) < 0))
		return (close(fdSocket), std::cerr << "Error in bind()\n", -1);
	if (listen(fdSocket, 1) < 0)
		return (close(fdSocket), std::cerr << "Error in listen()\n", -1);
	return fdSocket;
}

int	check_extention(string nameFile, string	extention)
{
	int		start = nameFile.length() - extention.length();

	if (start < 0 || nameFile.substr(start, extention.length()) != extention)
		return (0);
	return (1);
}

int checkConfigFile(WebServer &web, string av)
{
	std::ifstream	readFile(av.c_str());
	string			configFile;
	int				fd;

	
	if (!check_extention(av, ".conf"))
		return (std::cerr << "Invalid File Format\n", 0);
	fd = open(av.c_str(), __O_DIRECTORY);
	if (fd != -1)
	{
		readFile.close();
		close(fd);
		std::cerr << "[" << av << "] Is Directory\n";
		return 0;
	}
	else if (!readFile.is_open())
	{
		close(fd);
		std::cerr << "[" << av << "] not found\n";
		return 0;
	}
	close(fd);
	getline(readFile, configFile, '\0');
	readFile.close();
	web.parseConfigFile(configFile);
	return 1;
}

int main(int ac, char *av[])
{
	EventManager	manager;
	
	if (ac != 2)
		return (std::cerr << "Should be: ./webserv [configuration file]\n", 1);
	try
	{
		if (!checkConfigFile(manager.getConfig(), av[1]))
			return 1;
		manager.setupServer();
		manager.startServer();
	}
	catch(const std::exception& e)
	{
		std::cerr << "\033[1;31mError ➜ \033[0m" << e.what() << "\n";
		return 1;
	}
	return 0;
}
