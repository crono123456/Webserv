#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <iostream>

#define BUF_SIZE 4096

void    fatal(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int ac, char **av)
{
    if (ac != 4)
    {
        fprintf(stderr, "Usage: %s ip:port /path file_path\n", av[0]);
        return 1;
    }

    char    ip[64];
    int     port;

    if (sscanf(av[1], "%63[^:]:%d", ip, &port) != 2)
        fatal("Invalid ip:port format");
    const char  *path = av[2];
    const char  *file_path = av[3];

    int file_fd = open(file_path, O_RDONLY);
    if (file_fd < 0)
        fatal("open file");

    struct stat st;
    if (fstat(file_fd, &st) < 0)
        fatal("fstat");

    long file_size = st.st_size;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
        fatal("socket");

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &addr.sin_addr) <= 0)
        fatal("inet_pton");

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
        fatal("connect");

    char header[1024];
    snprintf(header, sizeof(header),
        "POST %s HTTP/1.1\r\n"
        "Host: %s:%d\r\n"
        // "Content-Type: application/octet-stream\r\n"
        "Content-Length: %ld\r\n"
        "Connection: close\r\n"
        "\r\n",
        path, ip, port, file_size);

    if (send(sock, header, strlen(header), 0) < 0)
        fatal("send header");

    char buffer[BUF_SIZE];
	ssize_t bytes;

	while ((bytes = read(file_fd, buffer, sizeof(buffer))) > 0)
	{
		ssize_t total_sent = 0;

		while (total_sent < bytes)
		{
			ssize_t sent = send(sock, buffer + total_sent, bytes - total_sent, 0);
			if (sent < 0)
				fatal("send body");
			total_sent += sent;
		}
	}

	if (bytes < 0)
		fatal("read file");

	printf("File sent successfully ✅\n");

	// Optional but recommended: tell server you're done sending
	shutdown(sock, SHUT_WR);

	// Read server response
	printf("\n--- Server Response ---\n");
	while ((bytes = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0)
	{
		buffer[bytes] = '\0';
		printf("%s", buffer);
	}


    close(file_fd);
    close(sock);

    return 0;
}
