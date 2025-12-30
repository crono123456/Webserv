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
		throw runtime_error("Error: Many values");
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
				throw runtime_error("Error: Many values");
			conf.parseListen(values[0]);			
			break;
		case ROOT:
			if (values.size() !=  1)
				throw runtime_error("Error: Many values");
			conf.root = values[0];
			break;
		case INDEX:
			if (nameBlock == "location")
				conf.index.clear();
			fillArrayIndex(conf.index, values);
			break;
		case METHOD:
			if (values.size() >  3)
				throw runtime_error("Error: Many values");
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
				throw runtime_error("Error: Many values");
			conf.uploadDir = values[0];
			break;
		case CGI:
			if (values.size() !=  2)
				throw runtime_error("Error: Many values");
			if (nameBlock == "location")
				conf.cgi.clear();
			conf.cgi[values[0]] = values[1];
			break;
		case CMBODYSIZE:
			if (values.size() !=  1)
				throw runtime_error("Error: Many values");
			convToBytes(values[0], conf.bodySize);
			break;
		case ERRORPAGE:
			if (values.size() !=  2)
				throw runtime_error("Error: Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("Error: must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("Error: must be between 100 and 599");
			if (nameBlock == "location")
				conf.errorPage.clear();
			conf.errorPage[nbr] = values[1];
			break;
		case LOGFILE:
			if (values.size() !=  1)
				throw runtime_error("Error: Many values");
			conf.logFile = open(values[0].c_str(), O_CREAT|O_WRONLY, 0644);
			//if (conf.logFile < 0)
			//	throw runtime_error(values[0] + ": not found");
			break;
		case RETURN:
			if (values.size() != 2)
				throw runtime_error("Error: Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("Error: must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("Error: must be between 100 and 599");
			conf.status = nbr;
			conf.URL = values[1];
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
	throw runtime_error(name + ": Invalid directive in " + nameBlock + " block");
}

static void	initialArrDirective(string arrDirective[], string nameBlock)
{
	if (nameBlock == "server")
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
}

void	Config::fillDirective(int start, int end, string configFile, string nameBlock)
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
		//@	Location Block-----------------------------|
		if (name == "location")
		{
			locations.push_back(Location());
			locations[locations.size() - 1].conf = *this;
			locations[locations.size() - 1].parseLocationBlock(configFile, start, values);
			continue;
		}
		//@--------------------------------------------|
		checkNames(*this, name, num, nameBlock);
		values.erase(values.begin());
		if (values.size() == 0)
			throw runtime_error(string("Value of ") + name + " is empty");
		applyDirective(num, *this, values, nameBlock);
		start += f - start;
	}
	cout << "--------------------------------\n";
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
	//@		IP.push_back(0);
	//@		PORT.push_back(80);

	//arrDirective[0]  = "listen";
	//arrDirective[1]  = "root";					//&
	//arrDirective[2]  = "index";					//&
	//arrDirective[3]  = "method";				//&
	//arrDirective[4]  = "showdir";				//&
	//arrDirective[5]  = "upload";				//&
	//arrDirective[6]  = "uploaddir";				//&
	//arrDirective[7]  = "cgi";			//@
	//arrDirective[8]  = "client_max_body_size";	//&
	//arrDirective[9]  = "error_page";	//@
	//arrDirective[10] = "logfile";				//&
	//arrDirective[11] = "return";				//&

	
	//numOfSim[0]  = -1;
	//numOfSim[1]  = 0;
	//numOfSim[2]  = 0;
	//numOfSim[3]  = 0;
	//numOfSim[4]  = 0;
	//numOfSim[5]  = 0;
	//numOfSim[6]  = 0;
	//numOfSim[7]  = -1;
	//numOfSim[8]  = 0;
	//numOfSim[9]  = -1;
	//numOfSim[10] = 0;
	//numOfSim[11] = 0;
}


//Config::Config(const Config& obj) { *this = obj; }

Config&	Config::operator=(const Config& obj)
{
	new (this) Config(obj);
	return *this;
}

Config::~Config()
{
	if (logFile != -1)
		close(logFile);
}