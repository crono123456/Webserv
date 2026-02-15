#include "Evariable.hpp"

char	*ft_strcopy(std::string str)
{
	size_t	i = 0;

	char	*dest = new	char[str.size() + 1];
	while (str[i])
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

void	Evariable::ft_setenv(void)
{
	std::map<std::string, std::string>::iterator	it = mymap.begin();
	std::string										str;
	size_t											i = 0;
	while (it != mymap.end())
	{
		str = it->first + "=" + it->second;
		env[i] = ft_strcopy(str);
		i++;
		it++;
	}
	env[i] = NULL;
}

std::string toUpper(const std::string &s)
{
    size_t      i = 0;
    std::string result = s;

    while (i < result.size())
    {
        result[i] =  std::toupper(result[i]);
		if (result[i] == '-')
			result[i] = '_';
        i++;
    }
    return(result);
}

Evariable::Evariable(Response &response)
{
	size_t				i = 0;
	std::stringstream	ss;
	std::string keys[] = {
		"GATEWAY_INTERFACE",
		"SCRIPT_NAME",
		"SCRIPT_FILENAME",
		"QUERY_STRING",
		"PATH_INFO",
		"SERVER_NAME",
		"SERVER_SOFTWARE",
		"REDIRECT_STATUS",
		"REQUEST_METHOD"
	};
	mymap[keys[0]] = "CGI/1.1";
	mymap[keys[1]] = response.request["path"].toString();
	if (mymap[keys[1]][0] != '/')
		mymap[keys[1]].insert(0, "/");
	mymap[keys[2]] = response.cgiFile;
	mymap[keys[3]] = response.Query_string;
	mymap[keys[4]] = response.Path_info;
	mymap[keys[5]] = "serverName";
	mymap[keys[6]] = "MyServer/0.1";
	mymap[keys[7]] = "200";
	mymap[keys[8]] = response.request.at("method").toString();
	while (i < response.request.at("headers").toJson().getKeys().size())
	{
		// if (response.request.at("headers").toJson().getKeys()[i] == "Content-Length" || response.request.at("headers").toJson().getKeys()[i] == "clientFd" || response.request.at("headers").toJson().getKeys()[i] == "port")
		// {
		// 	ss << response.request.              //.at(response.request.at("headers").toJson().getKeys()[i]).toString();
		// 	mymap[toUpper(response.request.at("headers").toJson().getKeys()[i])] = ss.str();
		// 	ss.clear();
		// 	ss.str("");
		// }
		// else if (response.request.at("headers").toJson().getKeys()[i] != "request_methodL")
		// 	mymap[toUpper(response.request.at("headers").toJson().getKeys()[i])] = response.request.at("headers").toJson()[response.request.at("headers").toJson().getKeys()[i]].toString();
		mymap[toUpper(response.request.at("headers").toJson().getKeys()[i])] = response.request.at("headers").toJson().at(response.request.at("headers").toJson().getKeys()[i]).toString();
		i++;
	}
	// std::cerr << response.request.at("headers").toJson() << std::endl;
	env = new char*[mymap.size() + 1];
	i = 0;
	ft_setenv();
	std::map<std::string, std::string>::iterator it = mymap.begin();
	while (it != mymap.end())
	{
		std::cerr << "------------------> " << it->first + "=" + it->second << std::endl;
		it++;
	}
	response.env = env;
}

Evariable::~Evariable(void)
{
}

char	**Evariable::getenv(void)
{
	return (env);
}
