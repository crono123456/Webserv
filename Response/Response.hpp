#ifndef RESPONSE_HPP
# define RESPONSE_HPP

# include "../multiplexing.hpp"
# include "../Json.hpp"
# include <sys/stat.h>
# include "CgiProcess.hpp"
# include "Evariable.hpp"

# define	ISDIRE			1
# define	ISFILE			2
# define	BUFFER_SIZE		8000
# define	NUMBER_LISTING 5
# define	SESSION_TIMEOUT 30

class cgiprocess;

class Response
{
	private:
	public:
		Response(json &request, Block blue_print, std::map<std::string, json>	&sess, EventManager::Event &event);
		Response(json &jsonValue, std::map<std::string, json> &sess, EventManager::Event &ev);
        ~Response(void);
		unsigned long				bytesSent;
		unsigned long				normalSize;
		unsigned long				bodySize;
		char						**env;
		char						**arv;
		DIR							*myDirectory;
		int							status_code;
		int							type;
		int							pid;
		bool						haveHeaderFormat;
		bool						removeHeaders;
		bool						icanRead;
		bool						icanReadListing;
		std::map<std::string, json>	&sessions;
		std::map<std::string, int>	arryFilesO;
		EventManager::Event			&event;
		std::string					buffer;
		std::string					path;
		std::string					OldPath;
		std::string					Query_string;
		std::string					Path_info;
		std::string					statusText;
		std::string					extension;
		std::string					cgiFile;
		std::string					contentType;
		std::string					Cookie;
		std::string					location;
		std::string					BufferListingDName;
		Block						blue_print;
		json						&request;
		json						filesToCloseJ;
		json						arryFilesOJ;
		std::string	generateHttpHeaders(void);
		std::string	getDate(void);
		std::string	generateHttpErrorPage(std::string statusCode);
		std::string	getContentType(void);
		std::string	getContentLength(void);
		std::string	ft_checkNewurl(std::string url, std::string newPath);
        std::string	generateRandom(int num);
        int			ft_findeErrorPage(void);
		int			searchInMap(void);
        int			checkfile(void);
        int			ft_findQuary(std::string real, std::string &newstr);
        int			session(void);
		int			fillinfo(void);
		int			ft_readStaticFileForSession(std::string FileName);
		void	    ft_removeCgiHeaders(void);
		void		checkDiUpload(void);
        void		ft_setResponseMembers(void);
        void		ft_parsURL(void);
        void		ft_isPathSafe(void);
        void		ft_pathType(void);
        void		ft_finde(void);
        void		ft_parsPath(void);
        void		ft_extensions(std::string str);
		void		ft_treatExFilAndDer(void);
		void		ft_PosteStaticFile(void);
        void		ft_readStaticFile(std::string FileName);
		void		ft_free(void);
        void		ft_getContentFile(void);
		void		ft_listDer(void);
		void		ft_Delete(void);
		void		DeleteStaticFile(std::string fileName);
		void		ft_PostMethod(void);
        void		checkForIndexFiles();
		void		splitInfo(void);
		void		closeFile(std::string name);
		void		trackedFiles(void);
		void		SendBffer(void);
		void		updateStatusCode(int statusCode);
		void		searchForAnyQuary(size_t size, size_t index);
		void		toValue(json &Data);
		void		setOFiles(json &Data);
		void		getOFiles(json &Data);
		void		fillOtherHeaders(void);
		void		removeOtherSid(std::string &header);
		json		toJson(void);
		void		generateFirstPartFromListingD(void);
		void		generateSecondPartFromListingD(void);
		void		treatException(const std::exception &e);
        // std::map<std::string, json>::iterator	split(std::string &str, char delimiter);
};

std::string	getStatusText(Response &response);

#endif