#include "blue_prints.hpp"

static void	convToBytes(string str, size_t& bodySize)
{
	int i = 0;
	int	n = 1024;

	if (!isdigit(str[i]))
		throw runtime_error("Invalid size of body\n");
	while (str[i])
	{
		if (!isdigit(str[i]) && str[i + 1] == '\0')
			break ;
		else if (!isdigit(str[i]) && str[i + 1])
			throw runtime_error("Invalid size of body\n");
		i++;
	}
	if (str[i] == 'K')
		bodySize = n * atoi(str.c_str());
	else if (str[i] == 'M')
		bodySize = powf(n, 2) * atoi(str.c_str());
	else if (str[i] == 'G')
		bodySize = powf(n, 3) * atoi(str.c_str());
	else
		throw runtime_error("Invalid character\n");
}

static void	checkMethods(vector<string> &values, char& methods)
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
			throw runtime_error(string("Invalid Method: ") + values[i]);
		i++;
	}
	methods = m;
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

static void	checkPermission(vector<string>& values, bool& var)
{
	if (values.size() !=  1)
		throw runtime_error("Many values");
	if (values[0] == "off")
		var = false;
	else if (values[0] == "on")
		var = true;
	else
		throw runtime_error("Invalid value : " + values[0]);
}

static void	applyDirective(int& num, Config& conf, vector<string> values, string &nameBlock)
{
	int	nbr;

	switch (num)
	{
		case LISTEN:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			conf.parseListen(values[0]);
			break;
		case ROOT:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			conf.root = values[0];
			break;
		case INDEX:
			if (nameBlock == "location")
				conf.index.clear();
			fillArrayIndex(conf.index, values);
			break;
		case METHOD:
			if (values.size() >  3)
				throw runtime_error("Many values");
			checkMethods(values, conf.methods);
			break;
		case SHOWDIR:
			checkPermission(values, conf.showDir);
			break;
		case UPLOAD:
			checkPermission(values, conf.upload);
			break;
		case UPLOADDIR:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			conf.uploadDir = values[0];
			break;
		case CGI:
			if (values.size() !=  2)
				throw runtime_error("Many values");
			if (nameBlock == "location")
				conf.cgi.clear();
			conf.cgi[values[0]] = values[1];
			break;
		case CMBODYSIZE:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			convToBytes(values[0], conf.bodySize);
			break;
		case ERRORPAGE:
			if (values.size() !=  2)
				throw runtime_error("Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("must be between 100 and 599");
			if (nameBlock == "location")
				conf.errorPage.clear();
			conf.errorPage[nbr] = values[1];
			break;
		case LOGFILE:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			conf.logFile = open(values[0].c_str(), O_CREAT|O_WRONLY, 0644);
			//if (conf.logFile < 0)
			//	throw runtime_error(values[0] + ": not found");
			break;
		case RETURN:
			if (values.size() != 2)
				throw runtime_error("Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("must be between 100 and 599");
			conf.status = nbr;
			conf.URL = values[1];
			break;
		case DELETESTATIC:
			checkPermission(values, conf.deleteStatic);
			break;
		case POSTSTATIC:
			checkPermission(values, conf.postStatic);
			break;
	}
}

static void	checkNames(Config& conf, string& name, int& num, string& nameBlock)
{
	int i = 0;
	while (i < NUM_ELEMENT)
	{
		if (conf.arrDirective[i] == name)
		{
			if (!conf.numOfSim[i])
			{
				num = i;
				conf.numOfSim[i]++;
			}
			else if (conf.numOfSim[i] == -1)
				num = i;
			else
				throw runtime_error(name + ": SPAM");
			return ;
		}
		i++;
	}
	throw runtime_error("Invalid directive in " + nameBlock + " block");
}

static void	initialArrDirective(string arrDirective[], string nameBlock)
{
	if (nameBlock != "location")
		arrDirective[0]  = "listen";
	else
		arrDirective[0] = "";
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
	arrDirective[12] = "post_static_file";
	arrDirective[13] = "delete_static_file";
}

static void	initialNumOfSim(int numOfSim[])
{
	numOfSim[0]  = -1;
	numOfSim[1]  = 0;
	numOfSim[2]  = 0;
	numOfSim[3]  = 0;
	numOfSim[4]  = 0;
	numOfSim[5]  = 0;
	numOfSim[6]  = 0;
	numOfSim[7]  = -1;
	numOfSim[8]  = 0;
	numOfSim[9]  = -1;
	numOfSim[10] = 0;
	numOfSim[11] = 0;
	numOfSim[12] = 0;
	numOfSim[13] = 0;
}

void	Config::fillDirective(int start, int end, string& configFile, string nameBlock, vector<Block>& servers)
{
	string	directive;
	int		f;

	initialArrDirective(arrDirective, nameBlock);
	initialNumOfSim(numOfSim);
	while (isspace(configFile[start]))
		start++;
	while (start < end)
	{
		vector<string>	values;
		string			name;
		int				num = -1;

		while (isspace(configFile[start]))
			start++;
		if (start >= end)
			break;
		f = configFile.find('\n', start);
		directive = configFile.substr(start, f - start);
		//LOG(directive); //!
		splitStr(directive, values);
		name = values[0];
		if ((name == "location" && nameBlock == name) || (name == "host" && nameBlock != "server"))
			throw runtime_error("Can not be " + name + " inside " + nameBlock);
		//@--Location Block-----------------------------@
		else if (name == "location")
		{
			Block	locationBlock;

			locationBlock.conf = *this;
			locationBlock.parseBlock(configFile, start, values, servers);
			locations.push_back(locationBlock);


			//locations.push_back(Block());
			//locations[locations.size() - 1].conf = *this;
			//locations[locations.size() - 1].parseBlock(configFile, start, values, servers);
			continue;
		}
		//*--Host Block---------------------------------*
		else if (name == "host")
		{
			Block	hostBlock;

			hostBlock.parseBlock(configFile, start, values, servers);
			if (!hostBlock.conf.IP.size())
			{
				hostBlock.conf.IP.push_back(0);
				hostBlock.conf.PORT.push_back(80);
			}
			servers.push_back(hostBlock);
			continue;
		}
		checkNames(*this, name, num, nameBlock);
		values.erase(values.begin());
		if (values.size() == 0)
			throw runtime_error("Value of [" + name + "] is empty");
		applyDirective(num, *this, values, nameBlock);
		start += f - start;
	}
	//&--Valid Block------------------------------------&
	nameBlock[0] = toupper(nameBlock[0]);
	cout << "\033[1m" <<  nameBlock <<  ":\033[0;32m OK\n\033[0m";
	usleep(500000);	//?	comment this if u don't want it
}

Config::Config()
{
	serverName = "default";
	methods = 7;
	bodySize = 1048576;
	showDir = false;
	upload = false;
	postStatic = false;
	deleteStatic = false;
	status = 200;
	logFile = -1;
}

Config::~Config()
{
	if (logFile != -1)
		close(logFile);
}
