//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
	int sockfd, sockfd_new, port, maxfd, optval = 1;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_addr_len;
	char buffer[1024];
	fd_set readfds, masterset;

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1) {
		perror("socket");
		return EXIT_FAILURE;
	}

	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
		perror("setsockopt");
		return EXIT_FAILURE;
	}

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(80);

	if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
		perror("bind");
		return EXIT_FAILURE;
	}

	if (listen(sockfd, 5) == -1) {
		perror("listen");
		return EXIT_FAILURE;
	}

	maxfd = sockfd;
	FD_ZERO(&masterset);
	FD_SET(sockfd, &masterset);

	while (1) {
		readfds = masterset;

		if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1) {
			perror("select");
			return EXIT_FAILURE;
		}

		for (int i = 0; i <= maxfd; i++) {
			if (FD_ISSET(i, &readfds)) {
				if (i == sockfd) {
					client_addr_len = sizeof(client_addr);
					sockfd_new = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);

					if (sockfd_new == -1) {
						perror("accept");
						continue;
					}

					FD_SET(sockfd_new, &masterset);

					if (sockfd_new > maxfd) {
						maxfd = sockfd_new;
					}

					printf("New connection from %s on port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
				} else {
					memset(buffer, 0, sizeof(buffer));

					if (recv(i, buffer, sizeof(buffer), 0) == 0) {
						close(i);
						FD_CLR(i, &masterset);
						continue;
					}

					printf("Received data: %s", buffer);
				}
			}
		}
	}

	close(sockfd);

	return EXIT_SUCCESS;
}