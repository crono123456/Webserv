//#include "blue_prints.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

//void	logFunctions()
//{

//}

int	creatSocketServer()
{
	int			fdSocket;
	sockaddr_in	addr;

	//@	Creating Server Socket
	fdSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (fdSocket < 0)
		return (std::cerr << "Error in socket()\n", -1);
	//@ Server Address
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(8080);
	//@	Binding
	if (bind(fdSocket, (struct sockaddr *)&addr, sizeof(addr) < 0))
		return (close(fdSocket), std::cerr << "Error in bind()\n", -1);
	//@ Listen for Incoming Connections
	if (listen(fdSocket, 1) < 0)
		return (close(fdSocket), std::cerr << "Error in listen()\n", -1);
	return fdSocket;
}

int main(int ac, char *av[])
{
	std::ifstream	readFile(av[1]);
	int				fd;
	if (ac != 2)
		return (std::cerr << "Should be: ./webserv [configuration file]\n", 1);
	fd = open(av[1], __O_DIRECTORY);
	if (fd != -1)
	{
		readFile.close();
		close(fd);
		std::cerr << "[" << av[1] << "]" << " Is Directory\n";
		return 1;
	}
	else if (!readFile.is_open())
	{
		close(fd);
		std::cerr << "[" << av[1] << "]" << " not found\n";
		return 1;
	}
	close(fd);
	if (!readFile.eof())
		std::cout << "is EMPTY\n";
	readFile.close();
	return 0;
}
