#ifndef RESPONSE_HPP
# define RESPONSE_HPP

#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <sstream>
#include "../multiplexing.hpp"
#include "../Json.hpp"
# include <iostream>
# include <cstring>
# include <cstdlib>
# include <climits>
# include <sys/stat.h>
# include <fcntl.h>
# include <unistd.h>
# include <filesystem>
# include <fstream>
# include <dirent.h>
# include "CgiProcess.hpp"
# include "Evariable.hpp"

# define	DIRE			1
# define	FIL				2
# define	CGI_TIMEOUT_MS	5000
# define	BUFFER_SIZE		8000
# define	SESSION_TIMEOUT 30

class cgiprocess;

class Response
{
	private:
	public:
		int							status_code;
		int							type;
		std::map<std::string, json>	&sessions;
		json						&request;
		Block						blue_print;
		int							pid;
		bool						iCanKillit;
		char						**arv;
		time_t						start;
		unsigned long						bytesSent;
		std::string					buffer;
		std::string					path;
		std::string					Query_string;
		std::string					Path_info;
		std::string					extension;
		std::string					cgiFile;
		std::vector<std::string>	directory_content;
		char						**env;
		std::string					contentType;
		unsigned long						bodySize;
		unsigned long						normalSize;
		bool						icanRead;
		std::map<std::string, int>	arryFilesO;
		json						filesToCloseJ;
		json						arryFilesOJ;
		std::string					statusText;
		std::string					Cookie;
		std::string					location;
		EventManager::Event			&event;
        Response(json &request, Block blue_print, std::map<std::string, json>	&sess, EventManager::Event &event);
		Response(json &jsonValue, std::map<std::string, json> &sess, EventManager::Event &ev);
		void		checkDiUpload(void);
        int			checkfile(void);
		int			searchInMap(void);
        void		ft_setResponseMembers(void);
        void		ft_parsURL(void);
        int			ft_findeErrorPage(void);
        void		ft_isPathSafe(void);
        void		ft_pathType(void);
        void		ft_finde(void);
        void		ft_parsPath(void);
        void		ft_extensions(std::string str);
        int			ft_findQuary(std::string real, std::string &newstr);
		void		ft_treatExFilAndDer(void);
		void		ft_PosteStaticFile(void);
		std::string	generateHttpHeaders(int check);
		std::string	getStatusText(void);
		std::string	getDate(void);
		std::string	generateHttpErrorPage(std::string statusCode);
		std::string	getContentType(void);
		std::string	getContentLength(void);
		std::string	ft_checkNewurl(std::string url, std::string newPath);
        void		ft_readStaticFile(std::string FileName);
		void		ft_free(void);
        int			session(void);
		int			fillinfo(void);
        std::string	generateRandom(int num);
        void		ft_getContentFile(void);
		void		ft_listDer(void);
		void		ft_geneHtml(void);
		void		ft_Delete(void);
		void		deleteStaticFile(void);
		void		ft_PostMethod(void);
        void		checkForIndexFiles();
		void		splitInfo(void);
		void		closeFile(std::string name);
		void		trackedFiles(void);
		void		SendBffer(void);
		void		updateStatusCode(int statusCode);
		void		searchForAnyQuary(size_t size, size_t index);
		json		toJson(void);
		void		toValue(json &Data);
		void		setOFiles(json &Data);
		void		getOFiles(json &Data);
		int			ft_readStaticFileForSession(std::string FileName);
        // std::map<std::string, json>::iterator	split(std::string &str, char delimiter);
        ~Response(void);
};

#endif