#ifndef __MULTIPLEXING_HPP__
#define __MULTIPLEXING_HPP__

#include <poll.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctime>
#include <algorithm>
#include <signal.h>
#include <wait.h>
#include "blue_prints.hpp"


#define MAXPOLLFD 900

enum	events{
	ADDFD,
	ACCEPTCLIENT,
	READREQUEST,
	SENDRESPONSE,
	PIPEWRITE,
	PIPEREAD,
	REMOVEFD
};

enum	iotype{
	PIPEIN,
	PIPEOUT,
	CLIENT,
	SOCKET
};

enum	storage{
	FULL,
	NEW,
	REPLACE
};

class EventManager
{
	public:
		class	Event
		{
			public:
				EventManager	*_manager;
				time_t			_born;
				size_t			_index;
				int				_event;
				iotype			_type;
				json			_input;
				void			(Event::*_callBack)(json&);
				Event(EventManager *manager, size_t index, int event, events type, iotype fdtype, json input);
				Event(const Event &event);
				~Event();
				Event	&operator=(const Event &event);
				void	removeFd(json &input);
				void	addFd(json &input);
				void	acceptClient(json &input);
				void	readRequest(json &input);
				void	sendResponse(json &input);
				void	pipeWrite(json &input);
				void	pipeRead(json &input);
				void	addEvent(iotype type, json input);
				void	requeue();
				void	nextEvent(events type, json input);
				bool	timedout();
				void	remove();
				void	execute();
				WebServer			&getConfig();
				Block				&getHost(size_t index);
				map<string, json>	&getSessions();
				size_t	getIndex();
				void	createLinkEvent(size_t index, json input);
				json	getData();
				void	setPollEvent(int event);
				int		getFd();
				int		getRevent();
				json	toJson() const;
				string	getEventString() const;
				int		open(const string& path, int flags, mode_t mode);
				int		create(const string& path, int flags, mode_t mode);
				int		pipe(int fd[2]);
				int		fork();
				void	pop(int fd);
				void	close(int fd);
				void	unlink(const string& path);
				void	wait(int *wait_data);
		};
		EventManager();
		~EventManager();
		void	setupServer();
		void	startServer();
		void	stop();
		void	addSpEvent();
		void	removeSpEvent();
		void	check();
		WebServer			&getConfig();
		Block				&getHost(size_t index);
		map<string, json>	&getSessions();
		int		getFd(size_t index);
		json	getData(size_t index);
		void	setPollEvent(size_t index, int event);
		int		getRevent(size_t index);
		storage	isfree();
		void	createLinkEvent(size_t index, json input);
		void	createEvent(iotype type, json input);
		size_t	addNewFd(pollfd pfd, json metadata, storage store);
		void	removeFd(size_t index);
		void	addToFreeQueue(const Event &ev);
		void	runEvents();
		void	swapQueue();
		json	toJson();
		void	add_fd(size_t index, int fd);
		void	add_fname(size_t index, const string &path);
		void	add_pid(size_t index, pid_t pid);
		void	pop(size_t index, int fd);
		
		void	clean_fd(size_t index, int fd);
		void	clean_fname(size_t index, const string &path);
		void	clean_pid(size_t index, int *wait_data);
	private:
		size_t				_poll_fds;
		size_t				_file_fds;
		vector<pollfd>		_fds;
		vector<json>		_metadata;
		vector<size_t>		_free_space;
		size_t				_special_event;
		vector<Event>		_queue[2];
		int					_current_queue;
		bool				_running;
		WebServer			_config;
		map<string, json>	_sessions;
};

void	getIpPort(sockaddr_in &info, json &data);

#endif