#include "blue_prints.hpp"

int Config::shouldReturn = 0;

static void	applyDirective(int& num, Config& conf, vector<string> values, string &nameBlock)
{
	int	nbr;

	switch (num)
	{
		case LISTEN:
			if (values.size() !=  1)
				throw runtime_error("Many values");	//@	must change string
			conf.parseListen(values[0]);
			break;
		case ROOT:
			if (values.size() !=  1)
				throw runtime_error("Many values"); //@	must change string
			conf.root = values[0];
			break;
		case INDEX:
			fillVector(conf.index, values, nameBlock);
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
			checkSimilarity(values[0], conf.cgi);
			conf.cgi[values[0]] = values[1];
			break;
		case CMBODYSIZE:
			if (values.size() !=  1)
				throw runtime_error("Many values");
			convertToBytes(values[0], conf.max_body_size);
			break;
		case ERRORPAGE:
			if (values.size() !=  2)
				throw runtime_error("Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("Must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("must be between 100 and 599");
			if (nameBlock == "location")
				conf.errorPage.clear();
			checkSimilarity(nbr, conf.errorPage);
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
				throw runtime_error("Must be digit");
			nbr = atoi(values[0].c_str());
			if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
				throw runtime_error("must be between 100 and 599");
			conf.status = nbr;
			conf.URL = values[1];
			Config::shouldReturn = 1;
			break;
		case POST_STATIC:
			checkPermission(values, conf.postStatic);
			break;
		case DELETE_STATIC:
			checkPermission(values, conf.deleteStatic);
			break;
		case AUTH:
			if (values.size() < 2)
				throw runtime_error("must be great than one value");
			fillVector(conf.auth, values, nameBlock);
			break;
		case KEY_WORD:
			fillVector(conf.keyWord, values, nameBlock);
			break;
		case TODELETE_SESSION:
			if (values.size() != 1)
				throw runtime_error("Many values");
			conf.toDelete_session = values[0];
			break;
		case CLIENT_HEADER_BUFFER_SIZE:
			if (values.size() != 1)
				throw runtime_error("Many values");
			convertToBytes(values[0], conf.client_header_buffer_size);
			break;
		case LARGE_CLIENT_HEADER_BUFFER:
			size_t	nbr;
			size_t	large;
			size_t	r;

			if (values.size() != 2)
				throw runtime_error("Many values");
			if (!strIsDigit(values[0]))
				throw runtime_error("Must be digit");
			convertToBytes(values[1], conf.large_client_header_buffers);
			nbr = atoi(values[0].c_str());
			large = conf.large_client_header_buffers;
			r = large * nbr;
			if (r / large != nbr)
				throw runtime_error("Value out of range");
			conf.large_client_header_buffers = r;
			break;
	}
}

static void	checkNames(Config& conf, string& name, int& num, string& nameBlock)
{
	int				i = 0;
	vector<string>	keys;

	if (conf.shouldReturn)
		throw runtime_error("There should be nothing after return");
	if (nameBlock == "host" && name == "listen")
		throw runtime_error("Invalid directive in " + nameBlock + " block");
	if (nameBlock == "location" && (name == "listen" || name == "large_client_header_buffers" || name == "client_header_buffer_size"))
		throw runtime_error("Invalid directive in " + nameBlock + " block");
	if (conf.arr.find(name) == conf.arr.end())
		throw runtime_error("Invalid directive in " + nameBlock + " block");
	keys = conf.arr.getKeys();
	while (i < NUM_ELEMENT)
	{
		if(keys[i] == name)
		{
			long&	a = conf.arr.at(name).toLong();
			if (!a)
			{
				num = i;
				a++;
			}
			else if (a == -1)
				num = i;
			else
				throw runtime_error(name + ": SPAM");
			return ;
		}
		i++;
	}











	//while (i < NUM_ELEMENT)
	//{
	//	if (conf.arrDirective[i] == name)
	//	{
	//		if (!conf.numOfSim[i])
	//		{
	//			num = i;
	//			conf.numOfSim[i]++;
	//		}
	//		else if (conf.numOfSim[i] == -1)
	//			num = i;
	//		else
	//			throw runtime_error(name + ": SPAM");
	//		return ;
	//	}
	//	i++;
	//}
	//throw runtime_error("Invalid directive in " + nameBlock + " block");
}

static void	initialArrDirective(json& arr)
{
	//if (nameBlock == "server")
	//	arrDirective[0]  = "listen";
	//else
	//	arrDirective[0] = "";
	//arrDirective[1]  = "cgi";
	//arrDirective[2]  = "error_page";
	//arrDirective[3]  = "method";
	//arrDirective[4]  = "showdir";
	//arrDirective[5]  = "upload";
	//arrDirective[6]  = "uploaddir";
	//arrDirective[7]  = "root";
	//arrDirective[8]  = "client_max_body_size";
	//arrDirective[9]  = "index";
	//arrDirective[10] = "logfile";
	//arrDirective[11] = "return";
	//arrDirective[12] = "post_static_file";
	//arrDirective[13] = "delete_static_file";
	//arrDirective[14] = "auth";
	//arrDirective[15] = "keyword";
	//arrDirective[16] = "toDelete_session";
	arr["listen"] = -1;
	arr["client_header_buffer_size"] = 0;
	arr["large_client_header_buffers"] = 0;
	arr["cgi"] = -1;
	arr["error_page"] = -1;
	arr["method"] = 0;
	arr["showdir"] = 0;
	arr["upload"] = 0;
	arr["uploaddir"] = 0;
	arr["root"] = 0;
	arr["client_max_body_size"] = 0;
	arr["index"] = 0;
	arr["logfile"] = 0;
	arr["return"] = 0;
	arr["post_static_file"] = 0;
	arr["delete_static_file"] = 0;
	arr["auth"] = 0;
	arr["keyword"] = 0;
	arr["toDelete_session"] = 0;
}

//static void	initialNumOfSim(int numOfSim[])
//{
//	int	i = 0;
//	while (i < NUM_ELEMENT)
//	{
//		if (i >= 3)
//			numOfSim[i] = 0;
//		else
//			numOfSim[i] = -1;
//		i++;
//	}
//	//numOfSim[0]  = -1;
//	//numOfSim[1]  = -1;
//	//numOfSim[2]  = -1;
//	//numOfSim[3]  = 0;
//	//numOfSim[4]  = 0;
//	//numOfSim[5]  = 0;
//	//numOfSim[6]  = 0;
//	//numOfSim[7]  = 0;
//	//numOfSim[8]  = 0;
//	//numOfSim[9]  = 0;
//	//numOfSim[10] = 0;
//	//numOfSim[11] = 0;
//	//numOfSim[12] = 0;
//	//numOfSim[13] = 0;
//	//numOfSim[14] = 0;
//	//numOfSim[15] = 0;
//	//numOfSim[16] = 0;
//}

void	Config::fillDirective(int start, int end, string& configFile, string nameBlock, vector<Block>& servers)
{
	string	directive;
	int		f;

	initialArrDirective(this->arr);
	//initialNumOfSim(numOfSim);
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
			continue;
		}
		//*--Host Block---------------------------------*
		else if (name == "host")
		{
			Block	hostBlock;

			hostBlock.parseBlock(configFile, start, values, servers);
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
	//#--Valid Block------------------------------------
	//nameBlock[0] = toupper(nameBlock[0]);
	//cout << "\033[1m" <<  nameBlock <<  "\033[0;32m [OK]\n\033[0m";
	//usleep(300000);	//?	comment this if u don't want it
}

Config::Config()
{
	//serverName = "default";
	methods = 1;
	max_body_size = 1048576;
	showDir = false;
	upload = false;
	postStatic = false;
	deleteStatic = false;
	status = 200;
	logFile = -1;
	toDelete_session = "delete.d";
	client_header_buffer_size = 1024;
	large_client_header_buffers = 32768;
}

Config::~Config()
{
	if (logFile != -1)
		close(logFile);
}
