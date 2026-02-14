#ifndef CGIPROCESS_HPP
#define CGIPROCESS_HPP

# include <iostream>
# include <poll.h>
# include <ctime>
# include <cstdlib>
# include <vector>
# include <unistd.h>
# include <sys/wait.h>
# include <stdlib.h>
#include "Response.hpp"

class	Response;

void    ft_executCgi(Response &respo);
void    ft_readCgi_output(Response &response);
void    ft_killprogram(Response &response);
void 	writToCGI(Response &response);

#endif