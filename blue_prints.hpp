#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <bitset>	//! optionally
#include "Json.hpp"

using std::cout;
using std::endl;
using std::cerr;

#define LOG(x) cout << "<" << x << ">\n"

typedef enum __method__{
	GET = 1,
	POST = 2,
	DELETE = 4
} method;

class Location;

class Config
{
	public:
		Config();
		~Config();
		string	arrDirective[15];
		string				serverName;
		char				methods;
		string				root;
		size_t				bodySize;
		vector<int>			IP;
		vector<int>			PORT;
		vector<string>		index;
		bool				showDir;
		bool				upload;
		string				uploadDir;
		map<string, string>	cgi;
		int					status;
		string				URL;
		map<int, string>	errorPage;
		int					logFile;
		vector<Location>	locations;
		int		fillDirective(int start, int end, string configFile);
		int		parseListen(string str);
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
};

class HttpRequest
{
	
};

class WebServer
{
	private:
		vector<string>	serverNames;
	public:
		WebServer(string &configFile);
		vector<Server>	servers;
		int				getIndexServer(string name); //*check if name included in serverNames
};

void	splitWithSep(string str, vector<string>& values, string seperator);
void	splitStr(string str, vector<string>& values);
int		strIsDigit(string& str);

#endif