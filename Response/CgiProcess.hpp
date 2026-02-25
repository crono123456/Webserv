#ifndef CGIPROCESS_HPP
#define CGIPROCESS_HPP

#include "Response.hpp"

class	Response;

void    ft_executCgi(Response &respo);
void    ReadCgiOutput(Response &response);
void    ft_killprogram(Response &response);
void 	writToCGI(Response &response);

#endif