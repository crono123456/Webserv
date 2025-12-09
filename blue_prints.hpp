#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <iostream>
#include <fstream>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

using std::cout;
using std::string;
using std::vector;

typedef enum __method__{
	GET = 1,
	POST = 2,
	DELETE = 4
} method;

class Config
{
	public:
		Config();
		string				serverName;
		char				methods;
		string				root;
		size_t				bodySize;
		string				alias;
		vector<int>			listen;
		vector<string>		index;
		bool				showDir;
		bool				upload;
		string				uploadDir;
		vector<string>		extention;
		vector<string>		executable;
		int					status;
		string				URL;
		vector<int>			errorCode;
		vector<string>		errorPage;
		int					logFile;
};

class Location
{
	public:
		Location();
		string			wayPoint;
		Config			conf;
};

class Server
{
	public:
		Server();
		Config				conf;
		vector<Location>	locations;
};

class HttpRequest
{
	public:
		size_t	index;
		method	request_method;
		string	path;
		int		status;
		string	contentType;
		string	contentSize;
		string	body;
};

class WebServer
{
	private:
		vector<string>	serverNames;
	public:
		WebServer(std::ifstream &file);
		vector<Server>	servers;
		int				getIndexServer(string name); //*check if name included in serverNames
};


#endif