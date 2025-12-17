#ifndef __JSON_HPP__
#define __JSON_HPP__

#include "JsonValue.hpp"

class json
{
	private:
		typedef map<string, JsonValue>::const_iterator iter;
		map<string, JsonValue>	_data;
	public:
		json();
		json(const json &j);
		json(map<string, JsonValue> data);
		json(pair<string, JsonValue> node);
		~json();
		JsonValue	&operator[](const string &key);
		json	&operator=(const json &j);
		string	toString() const;
		bool	find(const string &key) const;
		friend ostream	&operator<<(ostream &out,const json &t);
};

#endif