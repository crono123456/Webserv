#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <bitset>	//! optionally
#include "Json.hpp"

using std::cout;
using std::endl;
using std::cerr;
using std::runtime_error;

#define LOG(x) cout << "<" << x << ">\n"	//!	For Debug

#define NUM_ELEMENT 14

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
	POSTSTATIC,
	DELETESTATIC,
} directive;

class Block;

class Config
{
	public:
		Config();
		~Config();
		string				arrDirective[NUM_ELEMENT];
		int					numOfSim[NUM_ELEMENT];
		string				serverName;
		char				methods;
		string				root;
		size_t				max_body_size;
		vector<int>			IP;
		vector<int>			PORT;
		vector<string>		index;
		bool				deleteStatic;
		bool				postStatic;
		bool				showDir;
		bool				upload;
		string				uploadDir;
		map<string, string>	cgi;
		int					status;
		string				URL;
		map<int, string>	errorPage;
		int					logFile;
		vector<Block>		locations;
		void	parseListen(string str);
		void	fillDirective(int start, int end, string& configFile, string nameBlock, vector<Block>& servers);
};

class Block
{
	public:
		Block();
		string	wayPoint;
		Config	conf;
		void	parseBlock(string& configFile, int& start, vector<string>& values, vector<Block>& servers);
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
		vector<Block>	servers;
		int				getIndexServer(string name); //*check if name included in serverNames
		void			parseConfigFile(string& configFile);
};

void	splitWithSep(string str, vector<string>& values, string seperator);
void	splitStr(string str, vector<string>& values);
int		strIsDigit(string& str);
void	checkSimilarity(vector<int> v1, vector<int> v2);
void	checkSimilarity(vector<Block>& blocks, string& wayPoint);
void	checkSimilarity(vector<string> &values);
//void	checkSimilarity(vector<Block>& blocks, string& wayPoint, string& nameBlock);
//#------------Directive Functions------------------------------
void	convertToBytes(string str, size_t& max_body_size);
void	checkPermission(vector<string>& values, bool& var);
void	checkMethods(vector<string> &values, char& methods);
void	fillArrayIndex(vector<string>& arr, vector<string>& values);

#endif