#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "WebServer.hpp"

int main(int ac, char *av[])
{
	int			fdSocket;
	sockaddr_in	addr;

	if (ac != 2)
		return (std::cerr << "Should be: ./webserv [configuration file]\n", 1);
	//@	Creating Server Socket
	fdSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (fdSocket < 0)
		return (std::cerr << "Error in socket()\n", 1);
	//@ Server Address
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	addr.sin_port = htons(8080);
	//@	Binding
	if (bind(fdSocket, (struct sockaddr *)&addr, sizeof(addr) < 0))
		return (close(fdSocket), std::cerr << "Error in bind()\n", 1);
	//@ Listen for Incoming Connections
	if (listen(fdSocket, 1) < 0)
		return (close(fdSocket), std::cerr << "Error in listen()\n", 1);
}