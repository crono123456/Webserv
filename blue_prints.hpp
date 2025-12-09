#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <iostream>
#include <fstream>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

using std::string;
using std::vector;

#define GET 1
#define POST 2
#define DELETE 4

class Config
{
	public:
		string				serverName = "default";
		char				methods = 7;
		string				root;
		size_t				bodySize = 1048576;
		string				alias;
		vector<int>			listen;
		vector<string>		index;
		bool				showDir = false;
		bool				upload = false;
		string				uploadDir;
		vector<string>		extention;
		vector<string>		executable;
		int					status = 200;
		string				URL = "";
		vector<int>			errorCode;
		vector<string>		errorPage;
		int					logFile;
};

class Location
{
	public:
		string			wayPoint;
		Config			conf;
};

class Server
{
	public:
		Config				conf;
		vector<Location>	locations;
};

class WebServer
{
	private:
		vector<string>	serverNames;
	public:
		WebServer();
		vector<int>		fdsSocket;
		vector<Server>	servers;
		int				getIndexServer(string name); //*check if name included in serverNames
};

#endif