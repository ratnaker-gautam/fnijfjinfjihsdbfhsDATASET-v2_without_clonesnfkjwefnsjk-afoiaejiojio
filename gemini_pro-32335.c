//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: portable
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 10240

struct client {
	int fd;
	struct sockaddr_in addr;
	char buf[MAX_REQUEST_SIZE];
	size_t buf_len;
};

static int server_fd;
static struct client clients[MAX_CLIENTS];
static int num_clients;

static void
handle_client(int fd)
{
	char *buf, *p;
	size_t buf_len;
	ssize_t n;

	buf = clients[fd - 3].buf;
	buf_len = clients[fd - 3].buf_len;

	while ((n = read(fd, buf + buf_len, MAX_REQUEST_SIZE - buf_len)) > 0) {
		buf_len += n;

		/* Look for end of HTTP request. */
		for (p = buf; p + 3 <= buf + buf_len; p++) {
			if (p[0] == '\r' && p[1] == '\n' &&
			    p[2] == '\r' && p[3] == '\n') {
				break;
			}
		}

		if (p + 3 <= buf + buf_len) {
			/* Found end of HTTP request. */
			*p = '\0';
			clients[fd - 3].buf_len = buf_len;
			break;
		}
	}

	if (n == -1) {
		if (errno == EAGAIN || errno == EWOULDBLOCK) {
			/* No data available, wait for more. */
			return;
		}

		err(1, "read");
	}

	if (buf_len == 0) {
		/* Client closed connection. */
		close(fd);
		clients[fd - 3].fd = -1;
		num_clients--;
		return;
	}

	/* Process HTTP request. */
	printf("%s\n", buf);

	/* Send HTTP response. */
	dprintf(fd, "HTTP/1.1 200 OK\r\n"
	             "Content-Length: 11\r\n"
	             "Content-Type: text/plain\r\n"
	             "\r\n"
	             "Hello world!\n");

	close(fd);
	clients[fd - 3].fd = -1;
	num_clients--;
}

static void
signal_handler(int sig)
{
	int i;

	for (i = 0; i < MAX_CLIENTS; i++) {
		if (clients[i].fd != -1) {
			close(clients[i].fd);
		}
	}

	close(server_fd);
	exit(0);
}

int
main(int argc, char *argv[])
{
	struct sockaddr_in addr;
	socklen_t addrlen;
	int fd, i;

	memset(&clients, -1, sizeof(clients));

	if (argc != 2) {
		errx(1, "usage: %s <port>", argv[0]);
	}

	signal(SIGINT, signal_handler);

	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1) {
		err(1, "socket");
	}

	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(atoi(argv[1]));

	if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
		err(1, "bind");
	}

	if (listen(server_fd, MAX_CLIENTS) == -1) {
		err(1, "listen");
	}

	for (;;) {
		addrlen = sizeof(addr);

		fd = accept(server_fd, (struct sockaddr *)&addr, &addrlen);
		if (fd == -1) {
			if (errno == EAGAIN || errno == EWOULDBLOCK) {
				/* No new connections, wait for more. */
				continue;
			}

			err(1, "accept");
		}

		if (num_clients == MAX_CLIENTS) {
			/* Too many clients, close connection. */
			close(fd);
			continue;
		}

		for (i = 0; i < MAX_CLIENTS; i++) {
			if (clients[i].fd == -1) {
				clients[i].fd = fd;
				clients[i].addr = addr;
				num_clients++;
				break;
			}
		}

		handle_client(fd);
	}

	return 0;
}