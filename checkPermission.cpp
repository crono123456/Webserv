#include "blue_prints.hpp"

void	checkPermission(vector<string>& values, bool& var)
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
