#include "multiplexing.hpp"

int	parseBody(json& obj, EventManager::Event& event)
{
	//LOG("Body");
	json&			headers = obj.at("headers").toJson();
	string&			buff = obj.at("reqMssg").toString();
	size_t			contentLength;
	int				fd;
	string	nameFile = "bodyFile.body"; //@ getData()

	if (headers.find("Content-Length") == headers.end())
	{
		obj["status"] = 400;
		return 0;
	}
	contentLength = atoi(headers.at("Content-Length").toString().c_str());
	if (buff.length() < contentLength)
	{
		event.requeue();
		return 0;
	}
	fd = open(nameFile.c_str(), O_CREAT|O_TRUNC|O_WRONLY, 0644);
	if (fd < 0)
	{
		event.requeue();
		return 0;
	}
	write(fd, buff.substr(0, contentLength).c_str(), contentLength);
	obj["body"] = nameFile;
	buff.erase(0, contentLength);
	close(fd);
	return 1;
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
		headers[key] = headers[key].toString().append(", " + value);
	else
		headers[key] = value;
	return 1;
}

int	parseHeaders(json& obj)
{
	//LOG("Header");
	json&	headers = obj.at("headers").toJson();
	string&	buff = obj.at("reqMssg").toString();
	size_t	start = 0;
	size_t	end = buff.find("\r\n");
	string	line;
	//cout << "obj: " << obj;
	while (end != string::npos)
	{
		line = buff.substr(start, end - start);
		//LOG(line);
		if (line.empty())
		{
			obj["body"] = "";
			buff.erase(0, start + 2); //!
			return 1;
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
	{
		obj["status"] = 400;
		return 1;
	}
	if (words[0] != "DELETE" && words[0] != "POST" && words[0] != "GET")
	{
		obj["status"] = 501;
		return 1;
	}
	if (words[2] != "HTTP/1.1" && words[2] != "HTTP/1.0")
	{
		obj["status"] = 400;
		return 1;
	}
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
	int		(*arrFunc[])(json&) = {&parseRequestLine, &parseHeaders};

	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLIN))
		return (requeue());
	if(obj.empty())
	{
		obj["reqMssg"] = "";
		//obj["method"] = "";
		obj["status"] = 200;
		obj["parse"] = 0;
	}
	numBytes = recv(getFd(), buff, 2000, 0);
	if (numBytes <= 0)
		return (remove());
	obj.at("reqMssg").toString().append(buff, 0, numBytes);
	if (!arrFunc[obj.at("parse").toLong()](obj))
	{
		requeue();
		return ;
	}
	//obj.at("reqMssg").toString().append(buff, 0, numBytes);
	//if (obj.find("headers") == obj.end() && !parseRequestLine(obj, *this))
	//	return ;
	//if (obj.find("body") == obj.end() && !parseHeaders(obj, *this))
	//	return ;
	//if (obj.at("headers").toJson().find("Content-Length") != obj.at("headers").toJson().end())
	//	parseBody(obj, *this);
	obj.erase("parse");
	obj.erase("reqMssg");
	setPollEvent(POLLOUT);
	nextEvent(SENDRESPONSE, obj);
}
