#ifndef EVARIABLE_HPP
#define EVARIABLE_HPP

#include "Response.hpp"
#include <map>

class   Response;

class Evariable
{
    private:
        char								**env;
        std::map<std::string, std::string>	mymap;
    public:
        Evariable(Response &response);
        ~Evariable(void);
		void	ft_setenv(void);
		char	**getenv(void);
};


#endif