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
		// std::cerr << str << std::endl;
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
	if (s == "content-length" || s == "content-type")
		return (result);
    return("HTTP_" + result);
}

Evariable::Evariable(Response &response)
{
	size_t				i = 0;
	std::stringstream	ss;
	std::string			key;
	std::string keys[] = {
		"GATEWAY_INTERFACE",
		// "SCRIPT_NAME",
		"SCRIPT_FILENAME",
		"QUERY_STRING",
		"PATH_INFO",
		"SERVER_NAME",
		"SERVER_SOFTWARE",
		"REDIRECT_STATUS",
		"REQUEST_METHOD",
		"SERVER_PROTOCOL"
	};
	mymap[keys[0]] = "CGI/1.1";
	// mymap[keys[1]] = response.request.at("path").toString();
	if (mymap[keys[1]][0] != '/')
		mymap[keys[1]].insert(0, "/");
	mymap[keys[1]] = response.cgiFile;
	mymap[keys[2]] = response.Query_string;
	if (response.Path_info[0])
		mymap[keys[3]] = response.Path_info;
	else
		mymap[keys[3]] = "/";
	mymap[keys[4]] = "serverName";
	mymap[keys[5]] = "MyServer/0.1";
	mymap[keys[6]] = "200";
	mymap[keys[7]] = response.request.at("method").toString();
	mymap[keys[8]] = "HTTP/1.0";
	if (response.request.at("method").toString() == "POST")
	{
		ss << response.request.at("reqBody").toJson().at("max_size").toULong();
		mymap["CONTENT_LENGTH"] = ss.str();
	}
	while (i < response.request.at("headers").toJson().getKeys().size())
	{
		key = toUpper(response.request.at("headers").toJson().getKeys()[i]);
		if (key != "HTTP_TRANSFER_ENCODING")
			mymap[key] = response.request.at("headers").toJson().at(response.request.at("headers").toJson().getKeys()[i]).toString();
		i++;
	}
	env = new char*[mymap.size() + 1];
	i = 0;
	ft_setenv();
	response.env = env;
}

Evariable::~Evariable(void)
{
}

char	**Evariable::getenv(void)
{
	return (env);
}
