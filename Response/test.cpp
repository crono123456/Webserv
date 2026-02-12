#include <iostream>
#include <string>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "Response.hpp"
#include "Evariable.hpp"
#include "CgiProcess.hpp"
#include "../teamFiles/blue_prints.hpp"

#define PORT 8080

struct RequestInfo
{
    std::string method;
    std::string url;
    std::string content_type;
    std::string content_length;
    std::string cookie;
    std::string body;
};

static std::string trim(const std::string &s)
{
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t'))
        start++;

    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t'))
        end--;

    return s.substr(start, end - start);
}

RequestInfo parse_request(const std::string &request)
{
    RequestInfo info;
    std::istringstream stream(request);
    std::string line;

    /* ---------- Request line ---------- */
    if (std::getline(stream, line))
    {
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        std::istringstream first_line(line);
        first_line >> info.method >> info.url;
    }

    int n = 0;
    /* ---------- Headers ---------- */
    info.cookie = "";
    while (std::getline(stream, line))
    {
        if (line == "\r\n")
            break;
        if (!line.empty() && line[line.size() - 1] == '\r' && !n)
            line.erase(line.size() - 1);

        size_t pos = line.find(':');
        if (pos == std::string::npos)
            continue;

        std::string key = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));

        if (key == "Content-Type")
            info.content_type = value;
        else if (key == "Content-Length")
            info.content_length = value;
        else if (key == "Cookie")
            info.cookie = value;
        if (n == 1)
        {
            info.body = line;
        }
        if (line == "")
            n = 1;
    }
    std::getline(stream, line);
    info.body = line;
    return info;
}


int main()
{
    int server_fd;
    int client_fd;
    sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    struct RequestInfo test;

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt");
        return 1;
    }
    // 2. Setup address
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(0x7F000001);
    address.sin_port = htons(PORT);

    // 3. Bind
    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // 4. Listen
    if (listen(server_fd, 1) < 0)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }
    std::cout << "Server listening on port " << PORT << std::endl;
    client_fd = accept(server_fd, (sockaddr *)&address, &addrlen);
    if (client_fd < 0)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }
    std::map<std::string, json>		sessions;
    while (1)
    {
		std::cout << "Server listening on port " << PORT << std::endl;

        char buffer[BUFFER_SIZE];
        std::memset(buffer, 0, BUFFER_SIZE);
        recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        test = parse_request(buffer);
        json	request;
        request["request_method"] = test.method;
        if (test.method == "GET")
            request["request_methodL"] = GET;
        if (test.method == "POST")
            request["request_methodL"] = POST;
        if (test.method == "DELETE")
            request["request_methodL"] = DELETE;
        request["PATH"] = test.url;
        request["cookies"] = test.cookie;
        request["content_type"] = "text/html";
        request["content_length"] = 26;
        request["body"] = "/home/osouadi/Desktop/my_webserver/make_response/UserSpace/test.txt";
        request["clientFd"] = client_fd;
        std::cout << "bufff == {{{{{{" << buffer << "}}}}}}\n";
        Block	blue_print;
        Response	response(request, blue_print, sessions);
        // std::cout << send(client_fd, response.body.c_str(), response.body.size(), 0) << "\n";
    }
    
    close(client_fd);
    close(server_fd);

    return 0;
}
