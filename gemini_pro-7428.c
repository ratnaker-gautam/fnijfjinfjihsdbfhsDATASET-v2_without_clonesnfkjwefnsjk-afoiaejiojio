//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void syntax(char *progname);
void connect_scan(char *host);

int main(int argc, char *argv[])
{
	if (argc != 2) syntax(argv[0]);

	connect_scan(argv[1]);

	return 0;
}

void syntax(char *progname)
{
	fprintf(stderr, "Usage: %s <host>\n", progname);
	exit(1);
}

void connect_scan(char *host)
{
	int sockfd, port;
	struct sockaddr_in sa;

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0)
	{
		perror("socket");
		exit(1);
	}

	sa.sin_family = AF_INET;
	sa.sin_port = htons(0);
	if (inet_pton(AF_INET, host, &sa.sin_addr) < 0)
	{
		perror("inet_pton");
		exit(1);
	}

	if (connect(sockfd, (struct sockaddr *)&sa, sizeof(sa)) < 0)
	{
		perror("connect");
		exit(1);
	}

	socklen_t len = sizeof(port);
	if (getsockopt(sockfd, SOL_SOCKET, SO_LINGER, &port, &len) < 0)
	{
		perror("getsockopt");
		exit(1);
	}

	printf("port: %d\n", ntohs(port));

	close(sockfd);
}