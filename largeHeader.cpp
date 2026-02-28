#include "blue_prints.hpp"

void	largeHeader(size_t &large_client_header_buffers, vector<string> &values)
{
	size_t nbr;
	size_t large;
	size_t r;

	if (values.size() != 2)
		throw runtime_error("Many values");
	if (!strIsDigit(values[0]))
		throw runtime_error("Must be digit");
	convertToBytes(values[1], large_client_header_buffers);
	nbr = atoi(values[0].c_str());
	large = large_client_header_buffers;
	r = large * nbr;
	if (r / large != nbr)
		throw runtime_error("Value out of range");
	large_client_header_buffers = r;
}
