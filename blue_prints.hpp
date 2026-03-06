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

#define NUM_ELEMENT 19

typedef enum __method__{
	GET = 1,
	POST = 2,
	DELETE = 4
} method;

typedef enum __directive__{
	AUTH,
	CGI,
	CLIENT_HEADER_BUFFER_SIZE,
	CMBODYSIZE,
	DELETE_STATIC,
	ERRORPAGE,
	INDEX,
	KEY_WORD,
	LARGE_CLIENT_HEADER_BUFFER,
	LISTEN,
	LOGFILE,
	METHOD,
	POST_STATIC,
	RETURN,
	ROOT,
	SHOWDIR,
	TODELETE_SESSION,
	UPLOAD,
	UPLOADDIR
} directive;

class Block;

class Config
{
	public:
		Config();
		~Config();
		json				arr;
		string				arrDirective[NUM_ELEMENT];
		int					numOfSim[NUM_ELEMENT];
		char				methods;
		string				root;
		size_t				max_body_size;
		vector<int>			IP;
		vector<int>			PORT;
		vector<string>		index;
		vector<string>		auth;
		vector<string>		keyWord;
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
		string				toDelete_session;
		size_t				client_header_buffer_size;
		size_t				large_client_header_buffers;
		vector<Block>		locations;
		static int			shouldReturn;
		void	parseListen(string str);
		void	fillDirective(size_t start, size_t end, string& configFile, string nameBlock, vector<Block>& servers);
};

class Block
{
	public:
		Block();
		string	wayPoint;
		Config	conf;
		void	parseBlock(string& configFile, size_t& start, vector<string>& values, vector<Block>& servers);
};

class WebServer
{
	public:
		WebServer();
		vector<Block>	servers;
		//int				getIndexServer(string name); //*check if name included in serverNames
		void			parseConfigFile(string& configFile);
};

void	checkSimilarity(vector<int> v1, vector<int> v2);
void	checkSimilarity(vector<Block>& blocks, string& wayPoint);
void	checkSimilarity(vector<string> &values);
void	checkSimilarity(int& key, map<int, string>& m);
void	checkSimilarity(string& key, map<string, string>& m);
//#------------Helper Functions------------------------------
void	skipWhiteSpaces(string& str);
void	splitWithSep(string str, vector<string>& values, string seperator);
void	splitStr(string str, vector<string>& values);
bool	strIsDigit(string& str);
bool	strIsSpace(string& str);
void	strToUpper(string& str);
void	strtoLower(string& str);
//void	checkSimilarity(vector<Block>& blocks, string& wayPoint, string& nameBlock);
//#------------Directive Functions------------------------------
void	convertToBytes(string str, size_t& size);
void	checkPermission(vector<string>& values, bool& var);
void	methodsDirective(vector<string> &values, char& methods);
void	fillVector(vector<string>& arr, vector<string>& values, string &nameBlock);
void	largeHeader(size_t &large_client_header_buffers, vector<string> &values);
void	directiveReturn(vector<string>& values, int& status, string& URL);
void	errorPageDirective(vector<string>& values, map<int, std::string>& errorPage, string& nameBlock);

#endif