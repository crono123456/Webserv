#include "Response.hpp"

void	Response::updateStatusCode(int statusCode)
{
	std::stringstream	ss;

	ss << statusCode;
	this->status_code = statusCode;
	throw std::runtime_error(ss.str());
}

int	ft_checkCgiHeaders(std::string &str)
{
	size_t	pos = str.find(":");

    if (pos == std::string::npos || pos == 0)
		return (0);
    return (1);
}

std::string Tohixa(size_t number)
{
    std::string	base = "0123456789abcdef";
    std::string	result;

    while (number > 0)
    {
		result = base[number % 16] + result;
		number /= 16;
    }
    return (result + "\r\n");
}

void	Response::setOFiles(json &Data)
{
	std::map<std::string, int>::iterator	it = arryFilesO.begin();

	while (it != arryFilesO.end())
	{
		arryFilesOJ[it->first] = it->second;
		it++;
	}
	Data["arryFilesOJ"] = arryFilesOJ;  
}

json	Response::toJson(void)
{
	json	Data;

	Data["status_code"] = status_code;
	Data["type"] = type;
	Data["pid"] = pid;
	Data["bytesSent"] = bytesSent;
	Data["buffer"] = buffer;
	Data["path"] = path;
	Data["Query_string"] = Query_string;
	Data["Path_info"] = Path_info;
	Data["extension"] = extension;
	Data["cgiFile"] = cgiFile;
	Data["contentType"] = contentType;
	Data["bodySize"] = bodySize;
	Data["normalSize"] = normalSize;
	Data["icanRead"] = icanRead;
	Data["statusText"] = statusText;
	Data["Cookie"] = Cookie;
	Data["location"] = location;
	Data["filesToCloseJ"] = filesToCloseJ;
	Data["haveHeaderFormat"] = haveHeaderFormat;
	Data["removeHeaders"] = removeHeaders;
	Data["icanReadListing"] = icanReadListing;
	Data["BufferListingDName"] = BufferListingDName;
	setOFiles(Data);
	return (Data);
}

void	Response::getOFiles(json &Data)
{
	json						arry = Data.at("arryFilesOJ").toJson();
	std::vector<std::string>	fNames= arry.getKeys();
	size_t						i = 0;

	while (i < fNames.size())
	{
		arryFilesO[fNames[i]] = arry.at(fNames[i]).toLong();
		i++;
	}
}

void	Response::toValue(json &Data)
{
	status_code = Data.at("status_code").toLong();
	type = Data.at("type").toLong();
	pid = Data.at("pid").toLong();
	bytesSent = Data.at("bytesSent").toULong();
	buffer = Data.at("buffer").toString();
	path = Data.at("path").toString();
	Query_string = Data.at("Query_string").toString();
	Path_info = Data.at("Path_info").toString();
	extension = Data.at("extension").toString();
	cgiFile = Data.at("cgiFile").toString();
	contentType = Data.at("contentType").toString();
	bodySize = Data.at("bodySize").toULong();
	normalSize = Data.at("normalSize").toULong();
	icanRead = Data.at("icanRead").toBool();
	statusText = Data.at("statusText").toString();
	Cookie = Data.at("Cookie").toString();
	location = Data.at("location").toString();
	filesToCloseJ = Data.at("filesToCloseJ").toJson();
	haveHeaderFormat = Data.at("haveHeaderFormat").toBool();
	removeHeaders = Data.at("removeHeaders").toBool();
	icanReadListing = Data.at("icanReadListing").toBool();
	BufferListingDName = Data.at("BufferListingDName").toString();
	getOFiles(Data);
}

void	Response::closeFile(std::string name)
{
	std::vector<std::string>			filesToClose = filesToCloseJ.getKeys();
	std::vector<std::string>::iterator	it =
	std::find(filesToClose.begin(), filesToClose.end(), name);

	if (this->arryFilesO[name] >= 0)
		close(this->arryFilesO[name]);
	this->arryFilesO[name] = -1;
	if (it != filesToClose.end())
		filesToClose.erase(it);
}

void	Response::trackedFiles(void)
{
	std::vector<std::string>				filesToClose = filesToCloseJ.getKeys();
	size_t									i = 0;
	std::map<std::string, int>::iterator	it;

	while (i < filesToClose.size())
	{
		it = this->arryFilesO.find(filesToClose[i]);
		if (it != this->arryFilesO.end())
		{
			if (it->second >= 0)
				close(it->second);
			it->second = -1;
		}
		i++;
	}
	filesToCloseJ.clear();
}

void	Response::ft_free(void)
{
	size_t	i = 0;

	while (this->env && this->env[i])
	{
		delete[] this->env[i];
		i++;
	}
	if (this->env)
		delete[] this->env;
	this->env = NULL;
}

std::string	Response::ft_checkNewurl(std::string url, std::string newPath)
{
	size_t			size;

	size = url.rfind('/');
	if (size == url.size() - 1)
	{
		if (url != "/")
		{
			url.erase(size, 1);
			size = url.rfind('/');
		}
	}
	if (newPath == "..")
	{
		if (size == 0 || size == std::string::npos)
		{
			if (OldPath[0])
				return (OldPath);
            return "/";
		}
		url.erase(size, url.size() - size);
		return (url);
	}
	else if (newPath == ".")
		return (url);
	if(url[url.size() - 1] != '/')
		url += '/';
	return (url + newPath);
}

void	Response::checkForIndexFiles(void)
{
	std::string	path = this->path;
	size_t		i = 0;
	struct stat	s;

	while (i < this->blue_print.conf.index.size())
	{
		path += this->blue_print.conf.index[i];
		if (!stat(path.c_str(), &s) && !S_ISDIR(s.st_mode))
		{
			this->path = path;
			this->bodySize = s.st_size;
			ft_extensions(this->path);
			return ;
		}
		path = this->path;
		i++;
	}
}

void	Response::generateFirstPartFromListingD(void)
{
	this->extension = ".html";
	this->buffer.append(
		"<!DOCTYPE html>\n"
		"<html lang=\"en\">\n"
		"<head>\n"
		"    <meta charset=\"UTF-8\">\n"
		"    <title>Index of ");
	this->buffer.append(this->path);
	this->buffer.append(
		"</title>\n"
		"    <style>\n"
		"        body {\n"
		"            font-family: monospace;\n"
		"            background: #000;\n"
		"            color: #fff;\n"
		"            font-size: 18px;\n"
		"        }\n"
		"        h1 {\n"
		"            font-size: 25px;\n"
		"            margin-bottom: 30px;\n"
		"        }\n"
		"        table {\n"
		"            width: 100%;\n"
		"            border-collapse: collapse;\n"
		"        }\n"
		"        th, td {\n"
		"            padding: 4px 8px;\n"
		"            text-align: left;\n"
		"        }\n"
		"        th {\n"
		"            border-bottom: 1px solid #aaa;\n"
		"        }\n"
		"        a {\n"
		"            text-decoration: none;\n"
		"        }\n"
		"        a:hover {\n"
		"            text-decoration: underline;\n"
		"        }\n"
		"    </style>\n"
		"</head>\n"
		"<body>\n"
		"    <h1>" );
		this->buffer.append(this->path);
		this->buffer.append(
		"</h1>\n"
		"    <table>\n"
		"        <tr>\n"
		"            <th>Name</th>\n"
		"        </tr>\n");
}

void	Response::generateSecondPartFromListingD(void)
{
	size_t			i = 0;
	struct dirent	*smydir;

	smydir = readdir(this->myDirectory);
	while (smydir)
	{
		this->buffer.append(
			"        <tr style=\"border-bottom:1px solid #ddd;\">\n"
			"            <td style=\"padding:6px 10px;\">\n"
			"                  <a href=\"");
		this->buffer.append(
			ft_checkNewurl(this->request.at("path").toString(), smydir->d_name));
		this->buffer.append(
			"\" style=\"text-decoration:none;color:#0066cc;\">");
		this->buffer.append(smydir->d_name);
		this->buffer.append(
			"</a>\n"
			"            </td>\n"
			"        </tr>\n");
		i++;
		if (i == NUMBER_LISTING)
			break ;
		smydir = readdir(this->myDirectory);
	}
	if (!smydir)
	{
		this->buffer.append(
			"    </table>\n"
			"</body>\n"
			"</html>\n");
		write(this->arryFilesO["StaticFileFD"], this->buffer.c_str(), this->buffer.size());
		this->buffer.clear();
		this->icanReadListing = true;
		return ;
	}
	write(this->arryFilesO["StaticFileFD"], this->buffer.c_str(), this->buffer.size());
	this->buffer.clear();
}

void	Response::ft_listDer(void)
{
	if (!this->myDirectory && !icanReadListing)
	{
		checkForIndexFiles();
		if (this->path[this->path.size() - 1] != '/')
		{
			this->type = ISFILE;
			this->blue_print.conf.cgi.clear();
			ft_getContentFile();
			return ;
		}
		request["connected"] = false;
		this->myDirectory = event.opendir(this->path);
		if (!this->myDirectory)
			updateStatusCode(500);
		this->BufferListingDName = "/tmp/" + this->request.at("ipClient").toString() + ".buff";
		this->arryFilesO["StaticFileFD"] = open(this->BufferListingDName.c_str(), O_RDWR | O_CREAT, 0644);
		if (this->arryFilesO["StaticFileFD"] < 0)
		{
			event.closedir();
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(500);
		}
		this->filesToCloseJ["StaticFileFD"];
		generateFirstPartFromListingD();
	}
	if (!icanReadListing)
	{
		generateSecondPartFromListingD();
		buffer.clear();
		request["Object"] = toJson();
		event.requeue();
	}
	else
	{
		if (this->myDirectory)
		{
			event.closedir();
			trackedFiles();
			struct stat	s;
			stat(this->BufferListingDName.c_str(), &s);
			this->bodySize = s.st_size;
		}
		ft_readStaticFile(this->BufferListingDName);
	}
}

int	Response::ft_findeErrorPage(void)
{
	struct stat								s;
	std::map<int, std::string>::iterator	it = this->blue_print.conf.errorPage.find(this->status_code);
	
	this->path = this->blue_print.conf.root;
	if (it != this->blue_print.conf.errorPage.end())
	{
		this->path += it->second;
		if (!stat(this->path.c_str(), &s) && !S_ISDIR(s.st_mode))
		{
			this->bodySize = s.st_size;
			ft_extensions(this->path);
			ft_readStaticFile(this->path);
			return (1);
		}
		return (0);
	}
	return (0);
}

std::string Response::generateHttpErrorPage(std::string statusCode)
{
    std::string			html;

	if (ft_findeErrorPage())
		return ("");
	this->extension = ".html";
    html += "<!DOCTYPE html>\r\n";
    html += "<html lang=\"en\">\r\n";
    html += "<head>\r\n";
    html += "    <meta charset=\"UTF-8\">\r\n";
    html += "    <title>" + statusCode + " " + getStatusText(*this) + "</title>\r\n";
    html += "    <style>\r\n";
    html += "        body { font-family: Arial, sans-serif; background: #f2f2f2; color: #333; text-align: center; padding: 50px; }\r\n";
    html += "        h1 { font-size: 50px; }\r\n";
    html += "        p { font-size: 20px; }\r\n";
    html += "        .code { font-weight: bold; font-size: 30px; }\r\n";
    html += "    </style>\r\n";
    html += "</head>\r\n";
    html += "<body>\r\n";
    html += "    <h1>" + statusCode + " " + getStatusText(*this) + "</h1>\r\n";
    html += "    <p>The server returned an error while trying to process your request.</p>\r\n";
    html += "    <p class=\"code\">Error " + statusCode + ": " + getStatusText(*this) + "</p>\r\n";
    html += "</body>\r\n";
    html += "</html>\r\n";
	this->request["connected"] = false;
    return (html);
}

void	Response::ft_setResponseMembers(void)
{
	this->status_code = 0;
	this->type = 0;
	this->pid = 0;
	this->bodySize = 0;
	this->normalSize = 0;
	this->bytesSent = 0;
	this->icanRead = false;
	this->haveHeaderFormat = true;
	this->myDirectory = event.getdir();
	this->removeHeaders = false;
	this->arryFilesO["StaticFileFD"] = -1;
	this->arryFilesO["requestBodyFD"] = -1;
	this->arryFilesO["cgiOutputFD"] = -1;
	this->arryFilesO["StaticFileFDP"] = -1;
	this->arryFilesO["first_arryFdIN"] = -1;
	this->arryFilesO["first_arryFdOU"] = -1;
	this->arryFilesO["second_arryFdIN"] = -1;
	this->arryFilesO["second_arryFdOU"] = -1;
	this->env = NULL;
	this->arv = NULL;
	this->icanReadListing = false;
	if (this->request.find("Object") != this->request.end())
		toValue(this->request.at("Object").toJson());
}

void	Response::ft_extensions(std::string str)
{
	size_t	index = str.rfind('.');

	this->cgiFile = str;
	this->path = str;
	if (index == std::string::npos)
	{
		this->extension = "";
		return ;
	}
	this->extension = str.substr(index, str.size() - index);
}

void	ft_toUper(std::string &src)
{
	size_t	i = 0;

	while (src[i] && src[i] != ':')
	{
		src[i] = std::toupper(src[i]);
		if (src[i] == '-')
			src[i] = '_';
		i++;
	}
}

int	ft_tackeCgivalue(std::string src, Response &response, int &checkBodySize)
{
	ft_toUper(src);
    size_t			pos = src.find("STATUS:");
    size_t          i = 0;
	char			*end;
    
    if (pos != std::string::npos)
    {
        std::string str = src.substr(pos + 7);
        response.status_code = atoi(str.c_str());
        while (i < str.size() && (str[i] == ' ' || str[i] == '\t'))
            i++;
        while (isdigit(str[i]))
            i++;
        while (i < str.size() && (str[i] == ' ' || str[i] == '\t'))
            i++;
        response.statusText = str.substr(i, str.size() - i);
		return (1);
    }
    pos = src.find("CONTENT_TYPE:");
    if (pos != std::string::npos && !i)
	{
        response.contentType = src.substr(pos + 13);
		while (i < response.contentType.size() && (response.contentType[i] == ' ' || response.contentType[i] == '\t'))
            i++;
		response.contentType.erase(0, i);
		return (1);
	}
    pos = src.find("CONTENT_LENGTH:");
    if (pos != std::string::npos && !i)
	{
		response.bodySize = strtol(src.substr(pos + 15).c_str(), &end, 10);
		checkBodySize = response.bodySize;
		return (1);
	}
	return (0);
}

void    Response::ft_removeCgiHeaders(void)
{
	std::string str;
	size_t		end = 0;
	size_t		oend = 0;
	int			check = 0;
	int			checkBodySize = 0;

	end = buffer.find("\r\n");
	str = buffer.substr(0, end);
	while (1)
	{
		check = ft_checkCgiHeaders(str);
		if (!check)
			break ;
		check = ft_tackeCgivalue(str, *this, checkBodySize);
		if (check)
			buffer.erase(oend, end - oend + 2);
		if (!check)
			oend = end + 2;
		else
			end = oend - 2;
		if (!checkBodySize)
			bodySize -= str.size() + 2;
		end = buffer.find("\r\n", end + 2);
		str = buffer.substr(oend, end - oend);
		if (end == oend)
		{
			if (!checkBodySize)
				bodySize -= 2;
			return ;
		}
	}
	buffer.clear();
	removeHeaders = false;
	icanRead = false;
	contentType.clear();
	statusText.clear();
	bodySize = 0;
	updateStatusCode(502);
}

void	Response::SendBffer(void)
{
	unsigned long	size = buffer.size();
	long			newSize;

	if (removeHeaders)
	{
		ft_removeCgiHeaders();
		if (!contentType[0])
		{
			buffer.clear();
			removeHeaders = false;
			statusText.clear();
			updateStatusCode(502);
		}
	}
	if (!bytesSent)
		buffer.insert(0, generateHttpHeaders());
	newSize = this->buffer.size();
	// std::cerr << buffer << std::endl;
	ssize_t n = send(this->event.getFd(), this->buffer.c_str(), newSize, MSG_DONTWAIT);
	if (n >= 0)
	{
		bytesSent += size;
		if (n < newSize)
		{
			buffer.erase(0, n);
			request["Object"] = toJson();
			event.requeue();
		}
		else
			buffer.clear();
	}
}

void	Response::ft_readStaticFile(std::string FileName)
{
	char			buff[BUFFER_SIZE];
	ssize_t			n;
	
	if (buffer[0] || !this->bodySize)
		SendBffer();
	if (this->bytesSent == this->bodySize)
	{
		closeFile("StaticFileFD");
		if (icanRead || icanReadListing)
			DeleteStaticFile(FileName);
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
		return ;
	}
	if (this->arryFilesO["StaticFileFD"] < 0)
	{
		this->arryFilesO["StaticFileFD"] = open(FileName.c_str(), O_RDONLY);
		this->filesToCloseJ["StaticFileFD"];
		if (this->arryFilesO["StaticFileFD"] < 0)
			updateStatusCode(500);
	}
	n = read(this->arryFilesO["StaticFileFD"], buff, BUFFER_SIZE);
	this->buffer.append(buff, n);
	SendBffer();
	if (this->bytesSent < this->bodySize)
	{
		request["Object"] = toJson();
		event.requeue();
	}
	else
	{
		if (icanRead || icanReadListing)
			DeleteStaticFile(FileName);
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
	}
}


int	Response::ft_readStaticFileForSession(std::string FileName)
{
	char		buff[BUFFER_SIZE];
	struct stat	ss;
	ssize_t		n;
	
	if (this->arryFilesO[FileName.c_str()] < 0)
	{
		stat(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), &ss);
		bodySize = ss.st_size;
		this->arryFilesO[FileName.c_str()] = open(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), O_RDONLY);
		this->filesToCloseJ[FileName];
		if (this->arryFilesO[FileName.c_str()] < 0)
			updateStatusCode(500);
	}
	n = read(this->arryFilesO[FileName.c_str()], buff, BUFFER_SIZE);
	this->buffer.append(buff, n);
	this->bytesSent += n;
	splitInfo();
	if (this->bytesSent != this->bodySize || !n)
	{
		request["Object"] = toJson();
		event.requeue();
		return (1);
	}
	else
	{
		bodySize = 0;
		buffer.clear();
	}
	return(0);
}


int	Response::ft_findQuary(std::string real, std::string &newstr)
{
	struct stat	s;
	std::string	str;
	size_t		index = 0;

	index = real.find('?', 1);
	if (index != std::string::npos)
    	str = real.substr(0, index);
    while (index <= real.size())
    {
		if (stat(str.c_str(), &s))
			return (0);
        if (!S_ISDIR(s.st_mode))
		{
			newstr = str;
            return (index + 1);
		}
		if (str.size() == real.size())
			return (0);
        index = real.find('?', index + 1);
		if (index == std::string::npos)
        	index = real.size();
        str = real.substr(0, index);
    }
	return (0);
}

void	Response::searchForAnyQuary(size_t size, size_t index)
{
	if (!size)
	{
		size = this->path.find('?', index + 1);
		if (size != std::string::npos)
			size++;
	}
	if (size != std::string::npos)
	{
		this->Query_string = this->path.substr(size, this->path.size() - size);
		if (size)
			size--;
		if (index < size)
			this->Path_info = this->path.substr(index, size - index);
	}
	else
		this->Path_info = this->path.substr(index, this->path.size() - index);
}

void	Response::ft_parsPath(void)
{
	struct stat		s;
	std::string		str;
	size_t			index = 0;
	size_t			size = 0;

	size = ft_findQuary(this->path, str);
	index = this->path.find('/', 1);
	if (index != std::string::npos && !size)
    	str = this->path.substr(0, index);
    while (index <= this->path.size() && !size)
    {
		if (stat(str.c_str(), &s))
			return ;
        if (!S_ISDIR(s.st_mode))
            break ;
		if (str.size() == this->path.size())
			return ;
        index = this->path.find('/', index + 1);
		if (index == std::string::npos)
        	index = this->path.size();
        str = this->path.substr(0, index);
    }
	if (index != std::string::npos)
	{
		searchForAnyQuary(size, str.size());
	}
	ft_extensions(str);
}


void	Response::ft_isPathSafe(void)
{
	if (this->request.at("path").toString().find("/../") == std::string::npos
		&& this->request.at("path").toString().find("/..") == std::string::npos)
		return ;
	updateStatusCode(403);
}

void	Response::ft_finde(void)
{
	std::string	dest = this->path;
	size_t		i = 0;
	long		size = 0;
	size_t		start = 0;
	size_t		newsize = 0;

	while (i < this->blue_print.conf.locations.size())
	{
		start = this->blue_print.conf.locations[i].wayPoint.size();
		size = dest.size() - start;
		if (size <= (long)dest.size() && size >= 0)
			dest.erase(start, size);
		if (dest == this->blue_print.conf.locations[i].wayPoint)
		{
			size = this->blue_print.conf.locations[i].wayPoint.size();
			if (newsize <= start)
			{
				newsize = size;
				this->blue_print = this->blue_print.conf.locations[i];
			}
		}
		i++;
	}
	OldPath = this->path.substr(0, newsize);
	this->path.erase(0, newsize);
}

int	Response::searchInMap(void)
{
	size_t						i = 0;
	std::vector<std::string>	Stimeout;
	unsigned long				timeout = time(NULL);
	std::string					str = this->request.at("headers").toJson().at("cookie").toString();

	if (!str[0])
		return (0);
	std::map<std::string, json>::iterator	it = this->sessions.find(str);
	if (it != this->sessions.end())
	{
		it = this->sessions.begin();
		while (it != this->sessions.end())
		{
			if (it->second.at("Session_timeout").toULong() <= timeout)
				Stimeout.push_back(it->first);
			it++;
		}
		while (i < Stimeout.size())
		{
			sessions.erase(Stimeout[i]);
			i++;
		}
		if (this->sessions.find(str) == this->sessions.end())
			return (0);
		return (1);
	}
	return (0);
}

std::string	Response::generateRandom(int num)
{
	int			i = 0;
	std::string	newstr;
	const std::string	printable =
		"!\"#$%&'()*+,-./"
		"0123456789"
		":<=>?@"
		"ABCDEFGHIJK\"LMNOPQRSTUVWXYZ"
		"[\\]^_`"
		"abcdefghijklmnopqrstuvwxyz"
		"{|}~";

	while (i < num)
	{
		newstr += printable[rand() % printable.size()];
		i++;
	}
	return (newstr);
}

// std::map<std::string, json>::iterator	Response::split(std::string &str, char delimiter)
// {
// 	size_t	pos;

// 	pos = str.find(delimiter);
// 	if (pos != std::string::npos)
// 	{
// 		std::vector<std::string>::iterator it = std::find(this->blue_print.conf.keyWord.begin(), this->blue_print.conf.keyWord.end(), str.substr(0, pos));
// 		if (it == this->blue_print.conf.keyWord.end())
// 		{
// 			return (sessions.begin());
// 		}
// 		std::map<std::string, json>::iterator mapit = sessions.begin();
// 		while (mapit != sessions.end())
// 		{
// 			if (mapit->second.find(*it))
// 			{
// 				if (mapit->second.at(*it).toString() == str.substr(pos + 1, str.size() - (pos + 1)))
// 				{
// 					return (mapit);
// 				}
// 			}
// 			mapit++;
// 		}
// 		return (mapit);
// 	}
// 	return (sessions.end());
// }

void	Response::splitInfo()
{
	size_t				pos;
	std::string			key;
	std::string			str;
	std::stringstream	ss(buffer);
	std::string			requestCookie = this->request.at("headers").toJson().at("cookie").toString();

	while (std::getline(ss, str, '&'))
	{
		pos = str.find("=");
		if (pos != std::string::npos)
		{
			key = str.substr(0, pos);
			std::vector<std::string>::iterator it = std::find(this->blue_print.conf.keyWord.begin(), this->blue_print.conf.keyWord.end(), key);
			if (it == this->blue_print.conf.keyWord.end())
				return ;
			sessions[requestCookie][key] = str.substr(pos + 1, str.size() - (pos + 1));
		}
	}
}

int	Response::fillinfo(void)
{
	if (ft_readStaticFileForSession("StaticFileFD"))
		return (1);
	this->Cookie.clear();
	this->Cookie = "SID=";
	this->Cookie += generateRandom(10);
	this->sessions[this->Cookie];
	size_t						i = 0;
	std::vector<std::string>	Stimeout;
	unsigned long				timeout = time(NULL);
	
	this->sessions[this->Cookie]["Session_timeout"] = timeout + SESSION_TIMEOUT;
	std::map<std::string, json>::iterator	it = this->sessions.begin();
	while (it != this->sessions.end())
	{
		if (it->second["Session_timeout"].toULong() <= timeout)
			Stimeout.push_back(it->first);
		it++;
	}
	while (i < Stimeout.size())
	{
		sessions.erase(Stimeout[i]);
		i++;
	}
	return (0);
}

int	Response::session(void)
{
	// std::stringstream						ss(this->request.at("reqBody").toJson().at("nameFile").toString());
	// std::string								buff;
	// std::map<std::string, json>::iterator	it = this->sessions.end();

	srand(time(NULL));
	return (fillinfo());
	// while (std::getline(ss, buff, '&'))
	// {
	// 	it = split(buff, '=');
	// 	if (it == this->sessions.end())
	// 	{
	// 		return ;
	// 	}
	// 	else
	// 	{
	// 		if (!this->Cookie[0])
	// 			this->Cookie = it->first;
	// 		else
	// 		{
	// 			if (this->Cookie != it->first)
	// 				this->Cookie = "";
	// 		}
	// 	}
	// }
}

int	Response::checkfile(void)
{
	std::vector<std::string>::iterator	it = std::find(this->blue_print.conf.auth.begin(), this->blue_print.conf.auth.end(), path);

	if (it == this->blue_print.conf.auth.end())
		return (0);
	if (*it != this->blue_print.conf.auth[0] && this->request.at("method").toString() == "GET")
	{
		if (searchInMap())
		{
			return (1);
		}
		this->location = this->blue_print.conf.auth[0];
		location.erase(0, blue_print.conf.root.size());
		location.insert(0, OldPath);
		updateStatusCode(302);
	}
	if (*it == this->blue_print.conf.auth[0])
	{
		it++;
		if (searchInMap())
		{
			this->bodySize = 0;
			this->location = *it;
			location.erase(0, blue_print.conf.root.size());
			location.insert(0, OldPath);
			updateStatusCode(302);
		}
		if (this->request.at("method").toString() == "POST")
		{
			if (session())
				return (1);
			this->bodySize = 0;
			this->bytesSent = 0;
			this->location = *it;
			location.erase(0, blue_print.conf.root.size());
			location.insert(0, OldPath);
			updateStatusCode(302);
		}
	}
	return (1);
}

void	Response::ft_getContentFile(void)
{
	if (this->type == ISFILE)
	{
		checkfile();
		if (!env || this->extension[0] == '\0')
			ft_readStaticFile(this->path);
		else if (this->extension[0] != '\0' && env)
		{
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			this->arv = arv;
			this->bodySize = 0;
			ft_executCgi(*this);
		}
	}
	else
	{
		if (this->path[this->path.size() - 1] != '/')
			this->path += "/";
		if (!this->blue_print.conf.showDir)
			updateStatusCode(403);
		ft_listDer();
		return ;
	}
}

void	Response::ft_pathType(void)
{
	struct stat	s;

	ft_finde();
	this->path.insert(0, this->blue_print.conf.root);
	ft_parsPath();
	if (stat(this->path.c_str(), &s))
		return ;
	if (S_ISDIR(s.st_mode))
	{
		this->type = ISDIRE;
		if (this->path[this->path.size() - 1] != '/')
			this->path += "/";
		return ;
	}
	this->type = ISFILE;
	this->bodySize = s.st_size;
}

std::string	Response::getContentLength(void)
{
	std::stringstream	ss;

	ss << this->bodySize;
	return ("Content-Length: " + ss.str() + "\r\n");
}

std::string	getStatusText(Response &response)
{
	std::map<int, std::string>	myMap;

	if (!response.statusText[0])
	{
		myMap[200] = "OK";
		myMap[201] = "Created";
		myMap[204] = "No Content";
		myMap[301] = "Moved Permanently";
		myMap[302] = "Moved Temporarily";
		myMap[400] = "Bad Request";
		myMap[403] = "Forbidden";
		myMap[404] = "Not Found";
		myMap[500] = "Internal Server Error";
		myMap[501] = "Not Implemented";
		myMap[502] = "Bad Gateway";
		return (myMap[response.status_code]);
	}
	return (response.statusText);
}

std::string Response::getDate(void)
{
    std::time_t	now = std::time(NULL);
    char		buff[100];
    std::tm		*gmt = std::gmtime(&now);
	std::string	date;

    std::strftime(buff, sizeof(buff), "%a, %d %b %Y %H:%M:%S GMT", gmt);
	date = buff;
	date += "\r\nServer: MyServer/0.1";
    return (date);
}

std::string	Response::getContentType(void)
{
	std::map<std::string, std::string> mimeTypes;

	if (this->bodySize && this->contentType[0] == '\0')
	{
		mimeTypes[".html"] = "text/html";
		mimeTypes[".htm"]  = "text/html";
		mimeTypes[".css"]  = "text/css";
		mimeTypes[".txt"]  = "text/plain";
		mimeTypes[".csv"]  = "text/csv";
		mimeTypes[".xml"]  = "application/xml";
		mimeTypes[".js"]   = "application/javascript";
		mimeTypes[".png"]  = "image/png";
		mimeTypes[".jpg"]  = "image/jpeg";
		mimeTypes[".jpeg"] = "image/jpeg";
		mimeTypes[".gif"]  = "image/gif";
		mimeTypes[".bmp"]  = "image/bmp";
		mimeTypes[".svg"]  = "image/svg+xml";
		mimeTypes[".ico"]  = "image/x-icon";
		mimeTypes[".mp4"]  = "video/mp4";
		mimeTypes[".webp"] = "image/webp";
		mimeTypes[".pdf"]  = "application/pdf";
		mimeTypes[".doc"]  = "application/msword";
		mimeTypes[".docx"] = "application/vnd.openxmlformats-officedocument.wordprocessingml.document";
		mimeTypes[".xls"]  = "application/vnd.ms-excel";
		mimeTypes[".xlsx"] = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
		mimeTypes[".ppt"]  = "application/vnd.ms-powerpoint";
		mimeTypes[".pptx"] = "application/vnd.openxmlformats-officedocument.presentationml.presentation";
		if (mimeTypes.find(this->extension) != mimeTypes.end())
			return ("Content-Type: " + mimeTypes[this->extension] + "\r\n");
		return ("Content-Type: application/octet-stream\r\n");
	}
	return ("Content-Type: "+ this->contentType + "\r\n");
}

void	Response::DeleteStaticFile(std::string fileName)
{
	if (std::remove(fileName.c_str()))
		updateStatusCode(403);
	if (!this->status_code)
		this->status_code = 204;
}

void	Response::ft_Delete(void)
{
	if (this->type == ISDIRE)
		updateStatusCode(403);
	else if (this->type == ISFILE)
	{
		if (checkfile())
		{
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
			return ;
		}
		if (this->extension[0] != '\0' && env)
		{
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			this->arv = arv;
			this->bodySize = 0;
			ft_executCgi(*this);
		}
		else if (!env || this->extension[0] == '\0')
		{
			if (!this->blue_print.conf.deleteStatic)
				updateStatusCode(403);
			DeleteStaticFile(this->path);
			SendBffer();
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
		}
	}
}

void	Response::ft_PostMethod(void)
{
	if (this->type == ISFILE)
	{
		if (checkfile())
		{
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
		}
		else if (this->extension[0] != '\0' && env)
		{
			if (!this->blue_print.conf.upload)
			{
				DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
				updateStatusCode(403);
			}
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			this->arv = arv;
			this->bodySize = 0;
			ft_executCgi(*this);
		}
		else
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(400);
		}
	}
	else
	{
		size_t		pos = this->path.rfind('/');
		std::string	str;
		std::string	newpath = this->blue_print.conf.root + this->blue_print.conf.uploadDir;
		str = this->path.substr(0, pos);
		if (newpath != this->path)
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(403);
		}
		else
		{
			srand(time(NULL));
			this->path.append(generateRandom(10) + ".file");
			ft_PosteStaticFile();
		}
	}
}

void	Response::ft_parsURL(void)
{
	std::stringstream	ss;

	ft_isPathSafe();
	ft_pathType();
	if (this->blue_print.conf.URL[0] && this->blue_print.conf.URL != this->path)
	{
		if (this->blue_print.conf.status != 301 && this->blue_print.conf.status != 302)
			updateStatusCode(501);
		this->status_code = this->blue_print.conf.status;
		this->location = this->blue_print.conf.URL;
		ss << this->blue_print.conf.status;
		throw std::runtime_error(ss.str());
	}
	if (!(this->blue_print.conf.methods & this->request.at("request_methodL").toLong()))
		updateStatusCode(403);
	if (blue_print.conf.cgi.find(extension) != blue_print.conf.cgi.end())
	{
		if (this->type == ISFILE && this->extension[0] != '\0' && this->blue_print.conf.cgi.empty()
			&& !this->blue_print.conf.cgi[this->extension].c_str()[0])
			updateStatusCode(501);
		if (this->type == ISFILE && this->extension[0] != '\0' && !this->blue_print.conf.cgi.empty())
			Evariable	test(*this);
	}
}

void	Response::checkDiUpload(void)
{
	size_t		pos = this->path.rfind('/');
	std::string	str;
	std::string	newpath = this->blue_print.conf.root + this->blue_print.conf.uploadDir;

	if (pos != std::string::npos)
	{
		str = this->path.substr(0, pos);
		if (newpath != str)
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(403);
		}
	}
}

void	Response::ft_PosteStaticFile(void)
{
	ssize_t		num;
	char		buff[BUFFER_SIZE];
	std::string	requestCookie = this->request.at("headers").toJson().at("cookie").toString();

	if (path == this->blue_print.conf.toDelete_session)
	{
		if (requestCookie[0])
		{
			requestCookie.erase(0, 4);
			if (this->sessions.erase(requestCookie))
				requestCookie += "; Max-Age=0";
		}
		this->location = this->blue_print.conf.auth[0];
		location.erase(0, blue_print.conf.root.size());
		location.insert(0, OldPath);
		this->bodySize = 0;
		updateStatusCode(302);
		return ;
	}
	checkDiUpload();
	if (!this->blue_print.conf.upload)
	{
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(403);
	}
	if (this->arryFilesO["StaticFileFDP"] < 0)
	{
		this->arryFilesO["StaticFileFDP"] = open(this->path.c_str(), O_RDWR | O_CREAT, 0644);
		if (this->arryFilesO["StaticFileFDP"] < 0)
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(500);
		}
		this->filesToCloseJ["StaticFileFDP"];
		this->arryFilesO["requestBodyFD"] = open(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), O_RDONLY);
		if (this->arryFilesO["requestBodyFD"] < 0)
		{
			closeFile("StaticFileFDP");
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(500);
		}
		this->filesToCloseJ["requestBodyFD"];
	}
	num = read(this->arryFilesO["requestBodyFD"], buff, BUFFER_SIZE);
	this->bodySize += num;
	write(this->arryFilesO["StaticFileFDP"], buff, num);
	if (this->bodySize == this->request.at("reqBody").toJson().at("max_size").toULong() || !num)
	{
		trackedFiles();
		this->bodySize = 0;
		this->status_code = 201;
		this->location = this->path;
		this->path = this->request.at("reqBody").toJson().at("nameFile").toString();
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		SendBffer();
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
		return ;
	}
	request["Object"] = toJson();
	event.requeue();
}

void	Response::removeOtherSid(std::string &header)
{
	std::stringstream	ss(this->request.at("headers").toJson().at("cookie").toString());
	std::string			buff;
	size_t				pos = 0;

	while (std::getline(ss, buff,  ';'))
	{
		pos = buff.find(';');
		if (pos != std::string::npos)
			header += "Set-Cookie: " + buff.insert(pos, "; Max-Age=0") + "\r\n";
		else
			header += "Set-Cookie: " + buff.insert(buff.size(), "; Max-Age=0") + "\r\n";
	}
}

std::string	Response::generateHttpHeaders()
{
	std::stringstream	ss;
	std::string			headers;

	if (!this->status_code)
		this->status_code = 200;
	ss << this->status_code;
	headers = headers + "HTTP/1.1" + " ";
	headers += ss.str() + " " + getStatusText(*this) + "\r\n";
	if (this->location[0])
		headers += "Location: " + this->location + "\r\n";
	headers += "Date: " + getDate() + "\r\n";
	// if (this->bodySize || check)
	// {
	headers += getContentLength();
	headers += getContentType();
	// }
	// else if (this->location[0])
	// 	headers += getContentLength();
	if (this->Cookie.size() == 14 && !this->request.at("headers").toJson().at("cookie").toString()[0])
		headers += "Set-Cookie: " + this->Cookie + "\r\n";
	else if (this->Cookie[0])
	{
		removeOtherSid(headers);
		headers += "Set-Cookie: " + this->Cookie + "\r\n";
	}
	if (request.at("connected").toBool())
		headers += "Connection: keep-alive\r\n";
	else
		headers += "Connection: close\r\n";
	if (!icanRead)
		headers += "\r\n";
	return (headers);
}

void	Response::ft_treatExFilAndDer(void)
{
	if (this->request.at("method").toString() == "GET")
		ft_getContentFile();
	else if (this->request.at("method").toString() == "DELETE")
		ft_Delete();
	else if (this->request.at("method").toString() == "POST")
		ft_PostMethod();
	else
		updateStatusCode(501);
}

void	EventManager::Event::sendResponse(json &input){
	int			pevent = getRevent();

	if (pevent & (POLLERR | POLLHUP))
		return (mark(), remove());
	if (!(pevent & POLLOUT))
		return (postpone());
	if (input.at("method").toString() == "GET")
		input["request_methodL"] = GET;
	else if (input.at("method").toString() == "DELETE")
		input["request_methodL"] = DELETE;
	else if (input.at("method").toString() == "POST")
		input["request_methodL"] = POST;
	Response	response(input, getConfig().servers.back(), getSessions(), *this);
}

Response::Response(json &jsonValue, std::map<std::string, json> &sess, EventManager::Event &ev) : sessions(sess), event(ev), request(jsonValue)
{
	toValue(jsonValue.at("Object").toJson());
}

void	EventManager::Event::pipeWrite(json &input)
{
	int	pevent = getRevent();

	if (pevent & (POLLERR | POLLHUP))
		return (mark(), remove());
	if (!(pevent & POLLOUT))
		return (postpone());
	if (input.empty())
		input = getData();
	if (input.at("reqBody").toJson().find("max_size") == input.at("reqBody").toJson().end())
		input.at("reqBody").toJson()["max_size"] = 0UL;
	Response	response(input, this->getSessions(), *this);
	try
	{
		writToCGI(response);
	}
	catch(const std::exception& e)
	{}
}

void	EventManager::Event::pipeRead(json &input)
{
	int	pevent = getRevent();

	if (pevent & (POLLERR))
		return (mark(), remove());
	if (!(pevent & (POLLIN | POLLHUP)))
		return (postpone());
	if (input.empty())
		input = getData();
	if (input.find("headers") == input.end())
		input["headers"] = json(std::pair<std::string, JsonValue>("connection", JsonValue("close")));
	if (input.at("headers").toJson().find("content-length") == input.at("headers").toJson().end())
		input.at("headers").toJson()["content-length"] = "0";
	Response	response(input, this->getSessions(), *this);
	try
	{
		ReadCgiOutput(response);
	}
	catch(const std::exception& e)
	{}
}

void	Response::fillOtherHeaders(void)
{
	if (this->request.find("headers") == this->request.end())
		this->request["headers"] = json(std::pair<std::string, JsonValue>("connection", JsonValue("close")));
	if (this->request.at("headers").toJson().find("cookie") == this->request.at("headers").toJson().end())
		this->request.at("headers").toJson()["cookie"] = "";
	if (this->request.at("status").toLong() != 200)
		updateStatusCode(this->request.at("status").toLong());
	this->path = this->request.at("path").toString();
}

void	Response::treatException(const std::exception &e)
{
	if (this->status_code != 302 && this->status_code != 301)
		this->buffer = generateHttpErrorPage(e.what());
	if (this->buffer[0])
		this->bodySize = this->buffer.size();
	else
		this->bodySize = 0;
	SendBffer();
	if (env && this->status_code != 501)
		ft_free();
	if ((this->status_code == 302 || this->status_code == 301)
		&& (this->request.at("connected").toBool()))
	{
		event.setPollEvent(POLLIN);
		event.nextEvent(READREQUEST, json());
	}
	else
		event.remove();
}

int	checkStatusCode(int statusCode)
{
	std::vector<int>	validStatus;

	if (!statusCode)
		return (0);
	validStatus.push_back(200);
	validStatus.push_back(201);
	validStatus.push_back(204);
	validStatus.push_back(301);
	validStatus.push_back(302);
	if (std::find(validStatus.begin(), validStatus.end(), statusCode) != validStatus.end())
		return (0);
	return (1);
}

Response::Response(json &req, Block blue_print, std::map<std::string, json>	&sess, EventManager::Event &event) : sessions(sess), event(event), request(req)
{
	(void)blue_print;
	try
	{
		ft_setResponseMembers();
		fillOtherHeaders();
		if (checkStatusCode(status_code))
			updateStatusCode(status_code);
		if (icanRead)
		{
			this->path = this->request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
			ft_readStaticFile(this->path);
			return ;
		}
		this->blue_print = event.getHost(request.at("serverIndex").toULong());
		ft_parsURL();
		if (!this->type || (this->arryFilesO["StaticFileFDP"] != -1 && this->request.at("method").toString() == "POST"))
		{
			if (this->request.at("method").toString() == "POST")
				ft_PosteStaticFile();
			else
				updateStatusCode(404);
		}
		else
			ft_treatExFilAndDer();
	}
	catch (const std::exception &e)
	{
		treatException(e);
	}
}

Response::~Response(void)
{
}
