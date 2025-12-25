#include "blue_prints.hpp"

static int	checkNumOfPoints(string str, char c)
{
	int point = 0;
	int i = 0;

	while (str[i])
	{
		if (str[i] == c)
			point++;
		i++;
	}
	if (c == '.' && point != 3)
		return (cerr << "Invalid Syntax\n", 0);
	else if (c == ':' && point != 1)
		return (cerr << "Invalid Syntax\n", 0);
	return 1;
}

static int checkNumValid(vector<string>& ip)
{
	size_t i = 0;
	while (i < ip.size())
	{
		if (ip[i].size() > 3 || atoi(ip[i].c_str()) > 255)
			return (cerr << "Error: must be less than 256\n", 0);
		i++;
	}
	return 1;
}

int	partIP(string str, vector<int>& IP, vector<int>& PORT, int p)
{
	vector<string>	strIP;
	vector<string>	listen;
	size_t			i = 0;
	int				dot = 0;
	int				nbr;

	splitWithSep(str, listen, ":");
	if (p && listen.size() != 2)
		return (cerr << "Error: must be IP and PORT\n", 0);
	i = 0;
	while (listen[0][i])
	{
		if (listen[0][i] == '.')
			dot++;
		if (listen[0][i] != '.' && !isdigit(listen[0][i]))
			return (cerr << "Invalid IP: must be digit\n", 0);
		i++;
	}
	splitWithSep(listen[0], strIP, ".");
	if (strIP.size() != 4)
		return (cerr << "Invalid IP: must be 4 bytes\n", 0);
	if (!checkNumValid(strIP))
		return 0;
	memset(&nbr, atoi(strIP[0].c_str()), 4);
	memset(&nbr, atoi(strIP[1].c_str()), 3);
	memset(&nbr, atoi(strIP[2].c_str()), 2);
	memset(&nbr, atoi(strIP[3].c_str()), 1);
	IP.push_back(nbr);
	if (p)
	{
		if (!strIsDigit(listen[1]))
			return (cerr << "Invalid PORT: must be digit\n", 0);
		PORT.push_back(atoi(listen[1].c_str()));
	}
	else
		PORT.push_back(80);
	return 1;
}

int	Config::parseListen(string str)
{
	if (str.find('.') != -1UL && str.find(':') != -1UL)
	{
		if (!checkNumOfPoints(str, '.') || !checkNumOfPoints(str, ':'))
			return 0;
		if (!partIP(str, IP, PORT, 1))
			return 0;
	}
	else if (str.find('.') != -1UL)
	{
		if (!checkNumOfPoints(str, '.'))
			return 0;
		if (!partIP(str, IP, PORT, 0))
			return 0;
	}
	else
	{
		if (!strIsDigit(str))
			return (cerr << "Invalid PORT: must be digit\n", 0);
		IP.push_back(0);
		PORT.push_back(atoi(str.c_str()));
	}



	//{
	//	size_t j = 0;

	//	while (j < IP.size())
	//	{
	//		LOG(IP[j]);
	//		LOG(PORT[j]);
	//		j++;
	//	}
	//}
	return 1;
}
