#include "CgiProcess.hpp"

void    ft_killprogram(Response &response)
{
    kill(response.pid, SIGKILL);
    waitpid(response.pid, NULL, 0);
}

void	closeFile(Response &response, std::string name)
{
	std::vector<std::string>			filesToClose = response.filesToCloseJ.getKeys();
	std::vector<std::string>::iterator	it =
	std::find(filesToClose.begin(), filesToClose.end(), name);

	if (response.arryFilesO[name] >= 0)
		close(response.arryFilesO[name]);
	response.arryFilesO[name] = -1;
	if (it != filesToClose.end())
		filesToClose.erase(it);
}

void	trackedFiles(Response &response)
{
	std::vector<std::string>				filesToClose = response.filesToCloseJ.getKeys();
	size_t									i = 0;
	std::map<std::string, int>::iterator	it;

	while (i < filesToClose.size())
	{
		it = response.arryFilesO.find(filesToClose[i]);
		if (it != response.arryFilesO.end())
		{
			if (it->second >= 0)
				close(it->second);
			it->second = -1;
		}
		i++;
	}
	response.filesToCloseJ.clear();
}

int	ft_checkCgiHeaders(std::string str)
{
    size_t  pos = str.find(":");
    size_t  tpos = str.find(" ");
    size_t  spos = str.find("\t");

    if (pos == std::string::npos || pos == 0)
        return (0);
    if (spos < pos || tpos < pos)
        return (0);
    return (1);
}

void	ft_toUper(std::string &src)
{
	size_t	i = 0;
	while (src[i] && src[i] != ':')
	{
		src[i] = std::toupper(src[i]);
		i++;
	}
}

void	ft_tackeCgivalue(std::string src, Response &response)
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
		return ;
    }
    pos = src.find("CONTENT-TYPE:");
    if (pos != std::string::npos)
	{
        response.contentType = src.substr(pos + 13);
		if (response.contentType[0] == ' ' || response.contentType[0] == '\t')
			(response.contentType.erase(0, 1));
		return ;
	}
    pos = src.find("CONTENT-LENGTH:");
    if (pos != std::string::npos)
        response.normalSize = strtol(src.substr(pos + 15).c_str(), &end, 10);
}

void    ft_removeCgiHeaders(std::string &buff, Response &response)
{
    size_t		pos = buff.find("\r\n\r\n");
	std::string str;
	std::string src;
	size_t		end;
	size_t		oend = 0;

	if (pos != std::string::npos)
	{
        src = buff.substr(0, pos);
        end = src.find("\r\n");
        str = src.substr(0, end);
        while (1)
        {
            if (!ft_checkCgiHeaders(str))
                return ;
            ft_tackeCgivalue(str, response);
			if (end == std::string::npos)
                break ;
            oend = end + 2;
            end = src.find("\r\n", end + 2);
            str = src.substr(oend, end - oend);
        }
        buff.erase(0, pos + 4);
	}
}

void	CloseCgiBuff(Response &response)
{
	trackedFiles(response);
	ft_killprogram(response);
}

void	writeToBuffer(Response &response, std::string buff)
{
	long		size = response.normalSize - response.bodySize;
	if (size >= BUFFER_SIZE)
		size = BUFFER_SIZE;
	if (!response.normalSize)
		size = buff.size();
	ssize_t	n = write(response.arryFilesO["cgiOutputFD"], buff.c_str(), size);
	if (n > 0)
		response.bodySize += n;
	if (size < BUFFER_SIZE && !response.normalSize)
		response.normalSize = response.bodySize;
}

void    ft_readCgi_output(Response &response)
{
    char						buff[BUFFER_SIZE];
    ssize_t						n = 0;
    std::string					str;
	struct stat					ss;

	// std::cerr << "-------------------------------- " << std::endl;
	if (response.arryFilesO["cgiOutputFD"] < 0)
	{
		str = response.request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
		response.arryFilesO["cgiOutputFD"] = open(str.c_str(), O_RDWR | O_CREAT, 0644);
		response.filesToCloseJ["cgiOutputFD"];
		// std::cout << response.arryFilesO["cgiOutputFD"] << std::endl;
		// std::cout << response.request << std::endl;

		if (response.arryFilesO["cgiOutputFD"] < 0)
		{
			trackedFiles(response);
			ft_killprogram(response);
			response.status_code = 500;
			throw std::runtime_error("500");
		}
		stat(str.c_str(), &ss);
		response.normalSize = ss.st_size;
	}
	if ((time(NULL) - response.start >= CGI_TIMEOUT_MS && response.iCanKillit))
	{
		CloseCgiBuff(response);
		response.status_code = 500;
		throw std::runtime_error("500");
	}
    n = read(response.arryFilesO["first_arryFdIN"], buff, BUFFER_SIZE - 1);
	if (n < 0)
	{
		CloseCgiBuff(response);
		response.status_code = 500;
		throw std::runtime_error("500");
	}
	response.iCanKillit = 1;
	buff[n] = '\0';
	str = buff;
	ft_removeCgiHeaders(str, response);
	writeToBuffer(response, str);
	if (response.bodySize == response.normalSize)
	{
		response.icanRead = true;
		response.request["Object"] = response.toJson();

		CloseCgiBuff(response);
		response.event.remove();
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		return ;
	}
	response.request["Object"] = response.toJson();
	response.event.requeue();
}

void	ft_write(Response &response, std::string str)
{
	ssize_t	n = write(response.arryFilesO["second_arryFdOU"], str.c_str(), str.size());
	if (n > 0)
		response.bodySize += n;
	else if (n < 0)
		response.icanRead = true;
}

void	throwProgramError(Response &response)
{
	trackedFiles(response);
	ft_killprogram(response);
	response.status_code = 500;
	throw std::runtime_error("500");
}

void	deleteBodyFile(Response &response)
{
	if (std::remove(response.request.at("reqBody").toJson().at("nameFile").toString().c_str()))
	{
		ft_killprogram(response);
		response.status_code = 403;
		throw std::runtime_error("403");
	}
}

void writToCGI(Response &response)
{
	char		buff[BUFFER_SIZE];
	ssize_t		n;
	struct stat	ss;

	if (response.arryFilesO["requestBodyFD"] < 0)
	{
		response.arryFilesO["requestBodyFD"] = open(response.request.at("reqBody").toJson().at("nameFile").toString().c_str(), O_RDONLY, 0644);
		response.filesToCloseJ["requestBodyFD"];
		if (response.arryFilesO["requestBodyFD"] < 0)
			throwProgramError(response);
		stat(response.request.at("reqBody").toJson().at("nameFile").toString().c_str(), &ss);
		response.normalSize = ss.st_size;
	}
	n = read(response.arryFilesO["requestBodyFD"], buff, BUFFER_SIZE - 1);
	if (n < 0)
		throwProgramError(response);
	buff[n] = '\0';
	// std::cout << "[[[[[[[[[[[[[[[[[[" << buff << "]]]]]]]]]]]]]]]]]]" << std::endl;
	ft_write(response, buff);
	if (response.bodySize == response.request.at("reqBody").toJson().at("max_size").toULong() || response.icanRead)
	{
		closeFile(response, "requestBodyFD");
		// closeFile(response, "second_arryFdOU");
		response.icanRead = true;
		response.bodySize = 0;
		deleteBodyFile(response);
		response.event.remove();
		return ;
	}
	response.request["Object"] = response.toJson();
	response.event.requeue();
}

void	initFileTracking(Response &response, std::string name, int fd)
{
	response.arryFilesO[name] = fd;
	response.filesToCloseJ[name];
}

void	initPipe(Response &response)
{
	int first_arryFd[2];
	int second_arryFd[2];

	if (pipe(first_arryFd) < 0)
		throw std::runtime_error("500");
	initFileTracking(response, "first_arryFdIN", first_arryFd[0]);
	initFileTracking(response, "first_arryFdOU", first_arryFd[1]);
	if (pipe(second_arryFd) < 0)
	{
		trackedFiles(response);
		throw std::runtime_error("500");
	}
	initFileTracking(response, "second_arryFdIN", second_arryFd[0]);
	initFileTracking(response, "second_arryFdOU", second_arryFd[1]);
}

void	ft_free(Response &response)
{
	size_t	i = 0;

	while (response.env && response.env[i])
	{
		delete[] response.env[i];
		i++;
	}
	if (response.env)
		delete[] response.env;
	response.env = NULL;
}

void    ft_executCgi(Response &response)
{
	response.start = time(NULL);
	initPipe(response);
	response.pid = fork();
	if (response.request.find("reqBody") == response.request.end())
		response.request["reqBody"] = json(std::pair<std::string, JsonValue>("nameFile", JsonValue("/tmp/" + response.event.getData().at("ip").toString() + ".body")));
	if (response.pid < 0)
	{
		trackedFiles(response);
		throw std::runtime_error("500");
	}
	if (!response.pid)
	{
		chdir(response.path.c_str());
		if (dup2(response.arryFilesO["first_arryFdOU"], 1) < 0)
		{
			trackedFiles(response);
			std::exit(1);
		}
		if (dup2(response.arryFilesO["second_arryFdIN"], 0) < 0)
		{
			trackedFiles(response);
			std::exit(1);
		}
		trackedFiles(response);
		execve(response.blue_print.conf.cgi[response.extension].c_str(), response.arv, response.env);
		std::exit(1);
	}
	else
	{
		closeFile(response, "first_arryFdOU");
		closeFile(response, "second_arryFdIN");
		ft_free(response);
	}
	response.request["Object"] = response.toJson();
	response.request["index"] = response.event.getIndex();
	if (response.request.at("request_methodL").toLong() != GET)
	{
		response.request["fd"] = response.arryFilesO["second_arryFdOU"];
		response.event.addEvent(PIPEIN, response.request);
	}
	else
		closeFile(response, "second_arryFdOU");
	response.request["fd"] = response.arryFilesO["first_arryFdIN"];
	response.event.addEvent(PIPEOUT, response.request);
	response.event.setPollEvent(0);
}
