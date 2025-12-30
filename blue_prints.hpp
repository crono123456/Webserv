#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
//#include <string.h>
#include <fcntl.h>
#include <bitset>	//! optionally
#include "Json.hpp"

using std::cout;
using std::endl;
using std::cerr;
using std::runtime_error;

#define LOG(x) cout << "<" << x << ">\n"

#define NUM_ELEMENT 12

typedef enum __method__{
	GET = 1,
	POST = 2,
	DELETE = 4
} method;

typedef enum __directive__{
	LISTEN,
	ROOT,
	INDEX,
	METHOD,
	SHOWDIR,
	UPLOAD,
	UPLOADDIR,
	CGI,
	CMBODYSIZE,
	ERRORPAGE,
	LOGFILE,
	RETURN,
} directive;

class Location;

class Config
{
	public:
		Config();
		~Config();
		//Config(const Config& obj);
		Config& operator=(const Config& obj);
		string						arrDirective[NUM_ELEMENT];
		int							numOfSim[NUM_ELEMENT];
		string						serverName;
		char						methods;
		string						root;
		size_t						bodySize;
		vector<int>					IP;
		vector<int>					PORT;
		vector<string>				index;
		bool						showDir;
		bool						upload;
		string						uploadDir;
		map<string, string>			cgi;
		int							status;
		string						URL;
		map<int, string>			errorPage;
		int							logFile;
		vector<Location>			locations;
		void	parseListen(string str);
		void	fillDirective(int start, int end, string configFile, string nameBlock);
};

class Location
{
	public:
		Location();
		string			wayPoint;
		Config			conf;
		void			checkWayPoint(string& configFile, int& start, vector<string>& values);
		void			parseLocationBlock(string& configFile, int& start, vector<string>& values);
};

class Server
{
	public:
		//Server();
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
		WebServer();
		vector<Server>	servers;
		int				getIndexServer(string name); //*check if name included in serverNames
		void			parseConfigFile(string& configFile);
};

void	splitWithSep(string str, vector<string>& values, string seperator);
void	splitStr(string str, vector<string>& values);
int		strIsDigit(string& str);
void	checkSimilarity(vector<string> v1, vector<string> v2);
void	checkSimilarity(vector<int> v1, vector<string> v2);
void	checkSimilarity(vector<int> v1, vector<int> v2);

#endif