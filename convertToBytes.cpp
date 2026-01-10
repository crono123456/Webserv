#include "blue_prints.hpp"

void	checkLastChar(size_t& nbr, size_t& max_body_size, char& c)
{
	int		B = 1024;
	size_t	rPower;

	if (c == 'K')
		rPower = B;
	else if (c == 'M')
		rPower = powf(B, 2);
	else if (c == 'G')
		rPower = powf(B, 3);
	else
		throw runtime_error("Invalid character\n");
	max_body_size = rPower * nbr;
	if (max_body_size / rPower != nbr)
		throw runtime_error("Value out of range");
}

void	convertToBytes(string str, size_t& max_body_size)
{
	int					i = 0;
	std::stringstream	ss;
	size_t				nbr;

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
	ss << str;
	ss >> nbr;
	if (ss.fail())
		throw runtime_error("Value out of range");
	if (!str[i])
	{
		max_body_size = nbr;
		return ;
	}
	checkLastChar(nbr, max_body_size, str[i]);
}
