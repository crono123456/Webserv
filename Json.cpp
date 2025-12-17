#include "Json.hpp"

json::json(){}

json::json(const json &j):_data(j._data){}

json::json(map<string, JsonValue> data) : _data(data){}

json::json(pair<string, JsonValue> node){
	_data.insert(node);
}

string	json::toString() const
{
	std::string	value = "{";
	for (iter it = _data.begin(); it != _data.end(); it++)
	{
		iter	next = it;
		string	str = it->second.toPrintable();
		if (it->second.isString())
			str = string("\"") + str + "\"";
		std::advance(next, 1);
		value += "\"" + it->first + "\": " + str;
		if (next != _data.end())
			value += ", ";
	}
	
	value += "}";
	return (value);
}

bool	json::find(const string &key) const{
	return (_data.find(key) != _data.end());
}

json	&json::operator=(const json &j)
{
	if (this != &j)
	{
		_data = j._data;
	}
	return (*this);
}

JsonValue	&json::operator[](const string &key)
{
	return (_data[key]);
}

ostream	&operator<<(ostream &out, const json &j)
{
	out << j.toString();
	return (out);
}

json::~json(){}
