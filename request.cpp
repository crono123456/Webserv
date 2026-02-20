#include "multiplexing.hpp"




int parseBody_TransferEnconding(json& obj, EventManager::Event& e)
{
	(void)e;
	(void)obj;
	//json&			body = obj.at("reqBody").toJson();
	//string&			buff = obj.at("reqMssg").toString();
	//string&			name = body.at("nameFile").toString();
	//size_t&			size = body.at("size").toULong();
	//long&			fd = body.at("fd").toLong();
	//size_t			endHex = buff.find("\r\n");
	//size_t			start = 0;


	//buff.erase(0, start);
	return 1;
}

int	parseBody_ContentLength(json& obj, EventManager::Event& e)
{
	(void)e;
	json&			body = obj.at("reqBody").toJson();
	string&			buff = obj.at("reqMssg").toString();
	long&			fd = body.at("fd").toLong();
	string&			name = body.at("nameFile").toString();
	size_t&			cLength = body.at("max_size").toULong();
	size_t&			size = body.at("size").toULong();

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

int	checkLimitHeaders(size_t& size, size_t& index, WebServer& web)
{
	if (size > web.servers[index].conf.client_header_buffer_size 
		&& size > web.servers[index].conf.large_client_header_buffers )
		return 0;
	return 1;
}

size_t	getServerIndex(json& headers, WebServer& web)
{
	size_t	i = 0;
	string	host;

	if (headers.find("Host") == headers.end())
		return (web.servers.size() - 1);
	host = headers.at("Host").toString();
	while (i < web.servers.size())
	{
		if (host == web.servers[i].wayPoint)
			return i;
		i++;
	}
	return (web.servers.size() - 1);
}

int	getKeyValue(json& headers, json& obj, size_t& end, string& line)
{
	string	key;
	string	value;
	size_t	dPoint = line.find(':');
	size_t&	headerSize = headers["headerSize"].toULong();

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
		headers.at(key).toString() += ", " + value;
	}
	else
		headers[key] = value;
	headerSize += key.length() + value.length();
	return 1;
}

int	parseHeaders(json& obj, EventManager::Event& e)
{
	json&		headers = obj.at("headers").toJson();
	string&		buff = obj.at("reqMssg").toString();
	size_t		start = 0;
	size_t		end = buff.find("\r\n");
	string		line;
	WebServer&	web = e.getConfig();

	while (end != string::npos)
	{
		line = buff.substr(start, end - start);
		if (line.empty()) //@ Complete Headers
		{
			buff.erase(0, start + 2);
			obj["serverIndex"] = getServerIndex(headers, web);	//# Get index of servers when found Host
			if (!checkLimitHeaders(headers.at("headerSize").toULong(), obj.at("serverIndex").toULong(), web))	//#	check limits of header
				return (obj["status"] = 400, 1);
			if (obj.at("method").toString() == "GET" || obj.at("method").toString() == "DELETE")
				return (1);
			//if (headers.find("Content-Length") == headers.end() || (headers.find("Transfer-Encoding") == headers.end()
			//	|| (headers.find("Transfer-Encoding") != headers.end() && headers.at("Transfer-Encoding").toString() != "chunked")))
			//	return (obj["status"] = 400, 1);
			if (headers.find("Content-Length") == headers.end())
				return (obj["status"] = 400, 1);
			obj["reqBody"] = json();
			obj.at("reqBody").toJson()["size"] = 0UL;
			obj.at("reqBody").toJson()["nameFile"] = "/tmp/" + obj.at("ipClient").toString() + ".body";
			obj.at("reqBody").toJson()["fd"] = -1;
			obj.at("reqBody").toJson()["max_size"] = std::strtoul(headers.at("Content-Length").toString().c_str(), NULL, 10);
			if (web.servers[obj.at("serverIndex").toULong()].conf.max_body_size < obj.at("reqBody").toJson()["max_size"].toULong())	//#	Check if Content-Length greater than client_max_body_size
				return (obj["status"] = 400, 1);
			obj["parse"] = 2;
			return parseBody_ContentLength(obj, e);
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

int	parseRequestLine(json &obj, EventManager::Event& e)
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
	obj.at("headers").toJson()["headerSize"] = 0UL;
	obj["parse"] = 1;
	buff.erase(0, f + 2);
	return parseHeaders(obj, e);
}

void	EventManager::Event::readRequest(json &obj){
	ssize_t 		numBytes;
	int				pevent = getRevent();
	char			buff[8000];
	int				(*arrFunc[])(json&, Event&) = {&parseRequestLine, &parseHeaders, &parseBody_ContentLength, &parseBody_TransferEnconding};

	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLIN))
		return (requeue());
	if(obj.empty())
	{
		obj["ipClient"] = getData().at("ip").toString();
		obj["reqMssg"] = "";
		obj["method"] = ""; //!
		obj["status"] = 200;
		obj["parse"] = 0;
	}
	numBytes = recv(getFd(), buff, 8000, 0);
	if (numBytes <= 0)
		return (remove());
	obj.at("reqMssg").toString().append(buff, numBytes);
	if (!arrFunc[obj.at("parse").toLong()](obj, *this))
		return requeue();
	obj.erase("parse");
	obj.erase("reqMssg");
	obj.at("headers").toJson().erase("headerSize");
	// cerr << obj << endl;
	setPollEvent(POLLOUT);
	nextEvent(SENDRESPONSE, obj);
}
