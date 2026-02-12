#include <iostream>
// #include <sstream>
// #include <unistd.h>
// #include <ctime>
// #include <vector>
// #include <map>
// #include <fstream>
// #include "../teamFiles/Json.hpp"

// std::string	generateRandom(int num)
// {
// 	int	i = 0;
// 	std::string			newstr;
// 	const std::string	printable =
// 		" !\"#$%&'()*+,-./"
// 		"0123456789"
// 		":;<=>?@"
// 		"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
// 		"[\\]^_`"
// 		"abcdefghijklmnopqrstuvwxyz"
// 		"{|}~";

// 	while (i < num)
// 	{
// 		newstr += printable[rand() % printable.size()];
// 		i++;
// 	}
// 	return (newstr);
// }

// std::string	split(std::string &str, char delimiter)
// {
// 	std::vector<std::string>	yvector;
// 	std::vector<std::string>	key;
// 	size_t						pos;
// 	json						mdata;

// 	yvector.push_back("username");
// 	yvector.push_back("password");
// 	yvector.push_back("email");
// 	pos = str.find(delimiter);
// 	if (pos != std::string::npos)
// 	{
// 		std::vector<std::string>::iterator it = std::find(yvector.begin(), yvector.end(), str.substr(0, pos));
// 		if (it == yvector.end())
// 			return ("");
// 		mdata[*it] = str.substr(pos + 1, str.size() - (pos + 1));
// 		return (mdata[*it].toString());
// 	}
// 	return ("");
// }

// int	parsBodyS(void)
// {
// 	std::string	body = 
// 	"username=test_user_01&password=0123456789&email=test.user%40example.com"
// 	"&age=25&country=MA&city=Casablanca&remember_me=1&token=abc123XYZ789"
// 	"&session_id=SID_9f8a7b6c5d4e3f2a1&redirect=%2Fdashboard%3Ftab%3Dprofile"
// 	"&lang=en&theme=dark&login_time=1700000000&ip=192.168.1.100"
// 	"&user_agent=Mozilla%2F5.0+%28X11%3B+Linux+x86_64%29"
// 	"&bio=Hello+this+is+a+long+text+to+test+url+decoding+and+string+splitting+logic+in+a+custom+C%2B%2B+web+server"
// 	"&flag_admin=0&empty=&special_chars=%21%40%23%24%25%5E%26%2A%28%29%5B%5D%7B%7D%3B%3A%27%22%2C.%3C%3E%2F%3F%7C%5C";
// 	std::stringstream	ss(body);
// 	std::string			buff;

// 	while (std::getline(ss, buff, '&'))
// 	{
// 		split(buff, '=');
// 	}
// 	return(1);
// }

// // std::string	readDB(void)
// // {
// // 	std::string	serverName = "server1";
// // 	std::string	path = "/home/osouadi/Desktop/my_webserv/make_response/UserSpace/" + serverName + generateRandom(5) + "_DB" + ".db";
// // 	std::fstream fs(path, std::ios::in | std::ios::out | std::ios::app);

// // 	if (!fs.is_open())
// // 	{
// // 		std::ofstream	creat(path, std::ios::out);
// // 		creat.close();
// // 		fs.open(path, std::ios::in | std::ios::out | std::ios::app);
// // 		if (!fs.is_open())
// // 		{
// // 			return ("");
// // 			//throw;
// // 		}
// // 	}
// // 	parsDB(fs);
// // 	return ("");
// // }


// 	// std::vector<std::string>	myvector;

// 	// myvector.pushback("home.html");
// 	// myvector.pushback("home2.html");
// 	// myvector.pushback("home3.html");
// 	// myvector.pushback("home4.html");
// 	// myvector.pushback("home5.html");
// 	// if (myictor.find(myvector.begin(), myvector.end()) != myvector.end)
// 	// {
// 	// 	std::string	location = myvector[0];
// 	// 	// throw std::runtime_error("301");
// 	// }
// void	session(void)
// {
	
// }

#include <unistd.h>

int main()
{
    alarm(5);   // kill process after 5 seconds

    while (1)
    {
        // infinite loop
    }
}
