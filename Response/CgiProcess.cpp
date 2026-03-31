#include "CgiProcess.hpp"

void    ft_killprogram(Response &response)
{
    kill(response.pid, SIGKILL);
	response.event.wait(NULL);
}

void	removeTrakingFile(Response &response, std::string name)
{
	response.arryFilesO[name] = -1;
	response.filesToCloseJ.erase(name);
}

void	deleteBodyFile(Response &response, std::string name)
{
	if (std::remove(name.c_str()))
	{
		response.status_code = 403;
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("403");
	}
}

void	closeFile(Response &response, std::string name)
{
	std::vector<std::string>			filesToClose = response.filesToCloseJ.getKeys();
	std::vector<std::string>::iterator	it = std::find(filesToClose.begin(), filesToClose.end(), name);

	if (response.arryFilesO[name] >= 0)
		response.event.close(response.arryFilesO[name]);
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
    size_t  tpos = str.find("\r");
    size_t  spos = str.find(" ");

    if (pos == std::string::npos || pos == 0 || tpos == std::string::npos || spos == std::string::npos)
        return (0);
    if (spos < pos || tpos < pos)
        return (0);
    return (1);
}

void	writeToBuffer(Response &response, std::string buff)
{
	long	size = buff.size();
	size_t	pos;

	if (!ft_checkCgiHeaders(buff))
		response.haveHeaderFormat = false;
	ssize_t	n = write(response.arryFilesO["cgiOutputFD"], buff.c_str(), size);
	pos = buff.find("\r\n\r\n");
	if (pos != std::string::npos && response.haveHeaderFormat)
	{
		response.removeHeaders = true;
		response.indexStReading = response.bodySize + pos + 4;
	}
	else if (pos != std::string::npos && !response.haveHeaderFormat)
	{
		response.status_code = 502;
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("502");
	}
	if (n > 0)
		response.bodySize += n;
	if (size < BUFFER_SIZE && !response.normalSize)
		response.normalSize = response.bodySize - response.indexStReading;
}

void    ReadCgiOutput(Response &response)
{
    char		buff[BUFFER_SIZE];
    ssize_t		n = 0;
    std::string	str;
	struct stat	ss;

	if (response.status_code == 500)
	{
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("500");
	}
	if (response.arryFilesO["cgiOutputFD"] < 0)
	{
		str = response.request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
		response.arryFilesO["cgiOutputFD"] = response.event.create(str, O_RDWR | O_CREAT, 0644);
		if (response.arryFilesO["cgiOutputFD"] < 0)
		{
			response.status_code = 500;
			ft_killprogram(response);
			response.request["Object"] = response.toJson();
			response.event.remove();
			response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
			response.event.setPollEvent(POLLOUT);
			throw std::runtime_error("500");
		}
		response.filesToCloseJ["cgiOutputFD"];
	}
    n = read(response.arryFilesO["first_arryFdIN"], buff, BUFFER_SIZE);
	if (n < 0)
	{
		response.status_code = 500;
		ft_killprogram(response);
		closeFile(response, "cgiOutputFD");
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("500");
	}
	if (!n)
	{
		stat(str.c_str(), &ss);
		if (!response.normalSize)
			response.normalSize = ss.st_size;
		if (!response.normalSize)
		{
			response.status_code = 502;
			ft_killprogram(response);
			response.request["Object"] = response.toJson();
			response.event.remove();
			response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
			response.event.setPollEvent(POLLOUT);
			throw std::runtime_error("502");
		}
	}
	str.clear();
	str.append(buff, n);
	writeToBuffer(response, str);
	if (response.bodySize == response.normalSize || !n)
	{
		response.icanRead = true;
		closeFile(response, "cgiOutputFD");
		response.bodySize -= response.indexStReading;
		response.request["Object"] = response.toJson();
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
}

void	throwProgramError(Response &response)
{
	response.bodySize = 0;
	response.status_code = 500;
	closeFile(response, "requestBodyFD");
	deleteBodyFile(response, response.request.at("reqBody").toJson().at("nameFile").toString());
	ft_killprogram(response);
	response.request["Object"] = response.toJson();
	response.event.remove();
	response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
	response.event.setPollEvent(POLLOUT);
	throw std::runtime_error("500");
}


void writToCGI(Response &response)
{
	char		buff[BUFFER_SIZE];
	std::string	str;
	ssize_t		n;

	if (response.arryFilesO["requestBodyFD"] < 0)
	{
		response.arryFilesO["requestBodyFD"] = response.event.create(response.request.at("reqBody").toJson().at("nameFile").toString(), O_RDONLY | O_CREAT, 0644);
		if (response.arryFilesO["requestBodyFD"] < 0)
			throwProgramError(response);
		response.filesToCloseJ["requestBodyFD"];
		response.normalSize = response.request.at("reqBody").toJson().at("max_size").toULong();
	}
	n = read(response.arryFilesO["requestBodyFD"], buff, BUFFER_SIZE);
	if (n < 0)
		throwProgramError(response);
	str.append(buff, n);
	ft_write(response, str);
	if (response.bodySize == response.request.at("reqBody").toJson().at("max_size").toULong() || !n)
	{
		closeFile(response, "requestBodyFD");
		response.icanRead = true;
		response.bodySize = 0;
		deleteBodyFile(response, response.request.at("reqBody").toJson().at("nameFile").toString());
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.request["fd"] = response.arryFilesO["first_arryFdIN"];
		response.event.pop(response.arryFilesO["first_arryFdIN"]);
		response.event.addEvent(PIPEOUT, response.request);
		response.event.setPollEvent(0);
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

	if (response.event.pipe(first_arryFd) < 0)
		throw std::runtime_error("500");
	initFileTracking(response, "first_arryFdIN", first_arryFd[0]);
	initFileTracking(response, "first_arryFdOU", first_arryFd[1]);
	if (response.event.pipe(second_arryFd) < 0)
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
	initPipe(response);
	response.pid = response.event.fork();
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
	response.request["fd"] = response.arryFilesO["second_arryFdOU"];
	response.event.pop(response.arryFilesO["second_arryFdOU"]);
	response.event.setPollEvent(0);
	response.event.addEvent(PIPEIN, response.request);
}
