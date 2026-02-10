#include "multiplexing.hpp"

//!

static events	chooseEvent(iotype type)
{
	events	t[] = {PIPEREAD, PIPEWRITE, READREQUEST, ACCEPTCLIENT};
	return (t[type]);
}

static iotype	chooseIoType(events type)
{
	switch (type)
	{
		case ACCEPTCLIENT:
			return (SOCKET);
		case READREQUEST:
			return (CLIENT);
		case PIPEWRITE:
			return (PIPEOUT);
		case PIPEREAD:
			return (PIPEIN);
		default:
			return (CLIENT);
	}
}

//!

EventManager::Event::Event(EventManager *manager, size_t index, int event, events type, iotype fdtype, json input) : _manager(manager), _born(std::time(NULL)), _index(index), _event(event), _type(fdtype), _input(input){
	void	(Event::*callBacks[])(json&) = {&Event::addFd, &Event::acceptClient, &Event::readRequest, &Event::sendResponse, &Event::pipeRead, &Event::pipeWrite, &Event::removeFd};
	//std::cout << "created Event: " << getEventString() << std::endl;
	_callBack = callBacks[type];
}

EventManager::Event::Event(const Event &event) : _manager(event._manager), _born(event._born), _index(event._index), _event(event._event), _type(event._type), _input(event._input), _callBack(event._callBack){}

EventManager::Event::~Event(){}

EventManager::Event	&EventManager::Event::operator=(const Event &event) {
	_manager = event._manager;
	_born = event._born;
	_index = event._index;
	_event = event._event;
	_type = event._type;
	_input = event._input;
	_callBack = event._callBack;
	return (*this);
}

string	EventManager::Event::getEventString() const{
	string	types[] = {"PIPEIN", "PIPEOUT", "CLIENT", "SOCKET"};
	return (types[_type]);
}

json	EventManager::Event::toJson() const{
	json	j;
	tm		*time = localtime(&_born);
	char	buff[20];
	strftime(buff, 20, "%y/%m/%d %H-%M-%S", time);
	j["born"] = buff;
	j["index"] = _index;
	j["type"] = getEventString();
	j["input"] = _input;
	return (j);
}

void	EventManager::Event::requeue(){
	//std::cout << "requeue: " << getEventString() << "\n";
	_manager->addToFreeQueue(Event(*this));
}

void	EventManager::Event::execute(){ 
	(this->*_callBack)(_input);
}

void	EventManager::Event::remove(){
	_manager->addSpEvent();
	_manager->addToFreeQueue(Event(_manager, _index, -1, REMOVEFD, _type, json()));
}

void	EventManager::Event::nextEvent(events ev, json input){
	_manager->addToFreeQueue(Event(_manager, _index, 0, ev, chooseIoType(ev), input));
}

int	EventManager::Event::getRevent(){
	return (_manager->getRevent(_index));
}

int	EventManager::Event::getFd(){
	return (_manager->getFd(_index));
}

json	EventManager::Event::getData(){ return (_manager->getData(_index)); }

void	EventManager::Event::setPollEvent(int event){
	_manager->setPollEvent(_index, event);
}

//*!--------------eventsHelpers--------------!//

void	EventManager::Event::removeFd(json &input){
	(void)input;
	//std::cout << "called remove fd" << std::endl;
	//std::cout << "<[START]>\n";
	// _manager->stop();
	_manager->removeFd(_index);
	//std::cout << "<[END]>\n";
}

void	EventManager::Event::addFd(json &input){
	//std::cout << "called add fd" << std::endl;
	storage	s = _manager->isfree();
	pollfd	pfd;
	json	mt;
	size_t	index;
	events	event;

	if (s == FULL)
		return (requeue());
	//std::cout << "<[START]>\n";
	pfd.fd = input.at("fd").toLong();
	pfd.events = POLLIN;
	if (_type == PIPEOUT)
		pfd.events = POLLOUT;
	pfd.revents = 0;
	input.erase("fd");
	mt["expired"] = false;
	if (!input.empty())
	mt["data"] = input;
	index = _manager->addNewFd(pfd, mt, s);
	event = chooseEvent(_type);
	_manager->addToFreeQueue(Event(_manager, index, 0, event, chooseIoType(event), json()));
	//std::cout << "<[END]>\n";
}

static void	getIpPort(sockaddr_in &info, json &data){
	unsigned char	*buff;
	string	string;
	
	buff = reinterpret_cast<unsigned char *>(&info.sin_addr.s_addr);
	string = to_string((long)buff[0]) + '.';
	string += to_string((long)buff[1]) + '.';
	string += to_string((long)buff[2]) + '.';
	string += to_string((long)buff[3]);
	data["ip"] = string;
	data["port"] = to_string((long)ntohs(info.sin_port)); 
}

void	EventManager::Event::acceptClient(json &input){
	(void)input;
	//std::cout << "called accept Client\n";
	int			pevent = getRevent();
	int			fd;
	sockaddr_in	addr;
	socklen_t	len;
	json		data;
	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLIN))
		return (requeue());
	//std::cout << "<[START]>\n";
	len = sizeof(addr);
	std::memset(&addr, 0, sizeof(addr));
	fd = accept(getFd(), reinterpret_cast<sockaddr *>(&addr), &len);
	if (fd == -1)
		return (remove());
	data["fd"] = fd;
	data["parent"] = _index;
	getIpPort(addr, data);
	_manager->createEvent(CLIENT, data);
	requeue();
	//std::cout << "<[END]>\n";
}

void	EventManager::Event::readRequest(json &input){
	(void)input;
	//std::cout << "called read request\n";
	int			pevent = getRevent();
	char	buff[2000];
	//std::cout << _index << ", " << pevent << ", " << POLLHUP << std::endl;
	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLIN))
		return (requeue());
	//std::cout << "<[START]>\n";
	ssize_t size = recv(getFd(), buff, 1999, 0);
	if (size == -1)
		return (requeue());
	if (!size)
		return (remove());
	buff[size] = 0;
	//std::cout << "buff: " << buff << std::endl;
	json	j;
	j["buffer"] = buff;
	setPollEvent(POLLOUT);
	nextEvent(SENDRESPONSE, j);
	//std::cout << "<[END]>\n";
}

void	EventManager::Event::sendResponse(json &input){
	(void)input;
	//std::cout << "called send response\n";
	int			pevent = getRevent();
	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (!(pevent & POLLOUT))
		return (requeue());
	//std::cout << "<[START]>\n";
	ssize_t	size = send(getFd(), input.at("buffer").toString().c_str(), input.at("buffer").toString().size(), MSG_DONTWAIT);
	if (size == -1)
		return (requeue());
	setPollEvent(POLLIN);
	nextEvent(READREQUEST, json());
	//std::cout << "<[END]>\n";
}

void	EventManager::Event::pipeRead(json &input){
	(void)input;
	//std::cout << "called read pipe\n";
	//std::cout << "<[START]>\n";
	//std::cout << "<[END]>\n";
}

void	EventManager::Event::pipeWrite(json &input){
	(void)input;
	//std::cout << "called write pipe\n";
	//std::cout << "<[START]>\n";
	//std::cout << "<[END]>\n";
}
