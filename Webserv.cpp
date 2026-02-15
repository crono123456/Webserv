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
	int				i = 0;
	int				n = 0;

	while (configFile[i])
	{
		while (isspace(configFile[i]))
			i++;
		if (!configFile[i])
			break;
		if (!n && configFile.substr(i, 6) == "server")
		{
			Block	serverBlock;

			checkBlockServer(i + 6, configFile);
			serverBlock.parseBlock(configFile, i, values, servers);
			if (!serverBlock.conf.IP.size())
			{
				serverBlock.conf.IP.push_back(0);
				serverBlock.conf.PORT.push_back(htons(80));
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
	// 	size_t	len = servers.back().conf.IP.size();

	 	//cout << "\033[33m================ DEBUG ================\033[0m\n";

	// 	while (i < len)
	// 	{
	// 		// cout << "-----------------------Way Point: " << servers[i].wayPoint << endl;
	// 		// size_t	j = 0;
	// 		// while (j < servers[i].conf.index.size())
	// 		// {
	// 		// 	cout << "index: " << servers[i].conf.index[j] << endl;
	// 		// 	j++;
	// 		// }
	 		//cout << "client_header_buffer_size: " << servers.back().conf.client_header_buffer_size << endl;
	 		//cout << "large_client_header_buffers: " << servers.back().conf.large_client_header_buffers << endl;
	// 		i++;
	// 	}
	// 	cout << "\033[33m=======================================\033[0m\n";
	// }

}

























/******************************************


#include "multiplexing.hpp"

int	parseBody(json& obj)
{
	json&	body = obj.at("reqBody").toJson();
	string&	buff = obj.at("reqMssg").toString();
	long&	fd = body.at("fd").toLong();
	string&	name = body.at("nameFile").toString();
	long&	cLength = body.at("max_size").toLong();
	long&	size = body.at("size").toLong();

	if (fd == -1)
	{
		fd = open(name.c_str(), O_CREAT|O_TRUNC|O_WRONLY, 0644);
		if (fd == -1)
		{
			obj["status"] = 500;
			return 1;
		}
	}
	if (buff.length() + size >= (size_t)cLength)
	{
		write(fd, buff.c_str(), cLength - size);
		close(fd);
		body.erase("fd");
		buff.clear();
		return 1;
	}
	write(fd, buff.c_str(), buff.length());
	size += buff.length();
	buff.clear();
	return 0;
}

int	getKeyValue(json& headers, json& obj, size_t& end, string& line)
{
	string	key;
	string	value;
	size_t	dPoint = line.find(':');

	if (dPoint == string::npos)
		return 0;
	key = line.substr(0, dPoint);
	if (strIsSpace(key))
		return (obj["status"] = 400, 0);
	value = line.substr(dPoint + 1, end - dPoint + 1);
	skipWhiteSpaces(value);
	if (headers.find(key) != headers.end())
	{
		if (key == "Content-Length")
			return (obj["status"] = 400, 0);
		headers[key] = headers[key].toString().append(", " + value);
	}
	else
		headers[key] = value;
	return 1;
}

int	parseHeaders(json& obj)
{
	json&	headers = obj.at("headers").toJson();
	string&	buff = obj.at("reqMssg").toString();
	size_t	start = 0;
	size_t	end = buff.find("\r\n");
	string	line;

	while (end != string::npos)
	{
		line = buff.substr(start, end - start);
		if (line.empty()) //^ Complete Headers
		{
			buff.erase(0, start + 2);
			if (headers.find("Host") == headers.end())
				return (obj["status"] = 400, 1);
			if (obj.at("method").toString() == "GET")
				return (1);
			if (headers.find("Content-Length") == headers.end())
				return (obj["status"] = 400, 1);
			obj["reqBody"] = json();
			obj.at("reqBody").toJson()["max_size"] = atoi(headers.at("Content-Length").toString().c_str());
			obj.at("reqBody").toJson()["size"] = 0;
			obj.at("reqBody").toJson()["nameFile"] = "/tmp/" + obj.at("ipClient").toString() + ".body"; //^^^
			obj.at("reqBody").toJson()["fd"] = -1;
			obj["parse"] = 2;
			return parseBody(obj);
		}
		if (!getKeyValue(headers, obj, end, line))
		{
			if (obj.at("status").toLong() == 400)
				return 1;
			start = end + 2;
			end = buff.find("\r\n", start);
			continue ;
		}
		start = end + 2;
		end = buff.find("\r\n", start);
	}
	buff.erase(0, start);
	return 0;
}

int	parseRequestLine(json &obj)
{
	vector<string>	words;
	string& 		buff = obj.at("reqMssg").toString();
	size_t			f = buff.find("\r\n");

	if (f == string::npos)
		return 0;
	splitStr(buff.substr(0, f), words);
	if (words.size() != 3)
		return (obj["status"] = 400, 1);
	if (words[0] != "DELETE" && words[0] != "POST" && words[0] != "GET")
		return (obj["status"] = 501, 1);
	if (words[2] != "HTTP/1.1" && words[2] != "HTTP/1.0")
		return (obj["status"] = 400, 1);
	obj["method"] = words[0];
	obj["path"] = words[1];
	obj["httpVersion"] = words[2];
	obj["headers"] = json();
	obj["parse"] = 1;
	buff.erase(0, f + 2);
	return parseHeaders(obj);
}

void	EventManager::Event::readRequest(json &obj){
	ssize_t numBytes;
	int		pevent = getRevent();
	char	buff[2000];
	int		(*arrFunc[])(json&) = {&parseRequestLine, &parseHeaders, &parseBody};

	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLIN))
		return (requeue());
	if(obj.empty())
	{
		obj["ipClient"] = getData().at("ip");
		obj["reqMssg"] = "";
		obj["method"] = ""; //!
		obj["status"] = 200;
		obj["parse"] = 0;
	}
	numBytes = recv(getFd(), buff, 2000, 0);
	if (numBytes <= 0)
		return (remove());
	obj.at("reqMssg").toString().append(buff, 0, numBytes);
	if (!arrFunc[obj.at("parse").toLong()](obj))
		return requeue();
	obj.erase("parse");
	obj.erase("reqMssg");
	setPollEvent(POLLOUT);
	nextEvent(SENDRESPONSE, obj);
}
*/