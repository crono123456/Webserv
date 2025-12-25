#include "blue_prints.hpp"

static int	convToBytes(string str, size_t& bodySize)
{
	int i = 0;
	int	n = 1024;
	if (!isdigit(str[i]))
		return (cerr << "Invalid size of body\n", 0);
	while (str[i])
	{
		if (!isdigit(str[i]) && str[i + 1] == '\0')
			break ;
		else if (!isdigit(str[i]) && str[i + 1])
			return (cerr << "Invalid size of body\n", 0);
		i++;
	}
	if (str[i] == 'K')
		bodySize = n * atoi(str.c_str());
	else if (str[i] == 'M')
		bodySize = powf(n, 2) * atoi(str.c_str());
	else if (str[i] == 'G')
		bodySize = powf(n, 3) * atoi(str.c_str());
	else
		return (cerr << "Invalid character\n", 0);
	return 1;
}

static int	checkMethods(vector<string> &values, char& methods)
{
	size_t	i = 0;
	char	m = 0;
	while (i < values.size())
	{
		if (values[i] == "GET")
			m |= GET;
		else if (values[i] == "POST")
			m |= POST;
		else if (values[i] == "DELETE")
			m |= DELETE;
		else
		{
			cerr << "Invalid Method: " << values[i] << endl;
			return 0;
		}
		i++;
	}
	methods = m;
	return 1;
}

static void fillArrayIndex(vector<string>& arr, vector<string>& values)
{
	size_t i = 0;

	while (i < values.size())
	{
		arr.push_back(values[i]);
		i++;
	}
}

int	applyDirective(int& num, Config& conf, vector<string> values)
{
	//LOG(name);
	//{
	//	size_t j = 0;

	//	while (j < values.size())
	//	{
	//		LOG(values[j]);
	//		j++;
	//	}
	//}
	switch (num)
	{
		case 0:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			if (!conf.parseListen(values[0]))
				return 0;
			break;
		case 1:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			conf.root = values[0];
			break;
		case 2:
			fillArrayIndex(conf.index, values);
			break;
		case 3:
			if (values.size() >  3)
				return (cerr << "Error: Many values\n", 0);
			if (!checkMethods(values, conf.methods))
				return 0;
			break;
		case 4:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			if (values[0] == "off")
				conf.showDir = false;
			else if (values[0] == "on")
				conf.showDir = true;
			else
				return (cerr << "Invalid value : " << values[0] << endl, 0);
			break;
		case 5:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			if (values[0] == "off")
				conf.upload = false;
			else if (values[0] == "on")
				conf.upload = true;
			else
				return (cerr << "Invalid value : " << values[0] << endl, 0);
			break;
		case 6:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			conf.uploadDir = values[0];
			break;
		case 7:
			if (values.size() !=  2)
				return (cerr << "Error: Many values\n", 0);
			conf.cgi[values[0]] = values[1];
			break;
		case 8:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			if (!convToBytes(values[0], conf.bodySize))
				return 0;
			break;
		case 9:
			if (values.size() !=  2)
				return (cerr << "Error: Many values\n", 0);
			if (!strIsDigit(values[0]))
				return (cerr << "Error: must be digit\n", 0);
			conf.errorPage[atoi(values[0].c_str())] = values[1];
			break;
		case 10:
			if (values.size() !=  1)
				return (cerr << "Error: Many values\n", 0);
			conf.logFile = open(values[0].c_str(), O_CREAT|O_WRONLY, 0644);
			if (conf.logFile < 0)
				return (std::cerr << "\"" << values[0] << "\" not found\n", 0);
			break;
		case 11:
			if (values.size() != 2)
				return (cerr << "Error: Many values\n", 0);
			conf.status = atoi(values[0].c_str());
			conf.URL = values[1];
	}
	return 1;
}


int	checkNames(Config& conf, string& name, int& num)
{
	int i = 0;
	while (conf.arrDirective[i] != "")
	{
		if (conf.arrDirective[i] == name)
			return (num = i, 1);
		i++;
	}
	return (cerr << name << ": Invalid directive\n", 0);
}

int	Config::fillDirective(int start, int end, string configFile)
{
	string	directive;
	int		f;

	while (isspace(configFile[start]))
		start++;
	while (start < end)
	{
		vector<string>	values;
		string			name;
		int				num = -1;

		while (isspace(configFile[start]))
			start++;
		f = configFile.find('\n', start);
		directive = configFile.substr(start, f - start);
		//LOG(directive); //!
		splitStr(directive, values);
		name = values[0];
		if (name == "location")
		{
			{
				size_t j = 0;

				while (j < values.size())
				{
					LOG(values[j]);
					j++;
				}
			}
			//locations.push_back(Location());
			//locations[locations.size() - 1].wayPoint = values[0];
		}
		if (!checkNames(*this, name, num))
			return (0);
		values.erase(values.begin());
		if (values.size() == 0)
			return (cerr << "Value of " << name << " is empty\n", 0);
		if (!applyDirective(num, *this, values))
			return (0);
		start += f - start;
	}
	cout << "--------------------------------\n";
	return 1;
}

Config::Config()
{
	serverName = "default";
	methods = 7;
	bodySize = 1048576;
	showDir = false;
	upload = false;
	status = 200;
	logFile = -1;

	arrDirective[0]  = "listen";
	arrDirective[1]  = "root";
	arrDirective[2]  = "index";
	arrDirective[3]  = "method";
	arrDirective[4]  = "showdir";
	arrDirective[5]  = "upload";
	arrDirective[6]  = "uploaddir";
	arrDirective[7]  = "cgi";
	arrDirective[8]  = "client_max_body_size";
	arrDirective[9]  = "error_page";
	arrDirective[10] = "logfile";
	arrDirective[11] = "return";
}


Config::~Config()
{
	if (logFile != -1)
		close(logFile);
}