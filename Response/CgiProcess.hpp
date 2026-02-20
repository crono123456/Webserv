#ifndef CGIPROCESS_HPP
#define CGIPROCESS_HPP

#include "Response.hpp"

class	Response;

void    ft_executCgi(Response &respo);
void    ft_readCgi_output(Response &response);
void    ft_killprogram(Response &response);
void 	writToCGI(Response &response);

#endif