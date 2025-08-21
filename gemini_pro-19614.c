//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 5555
#define MAX_CLIENTS 10

struct client_info {
	int sockfd;
	struct sockaddr_in addr;
};

struct server_info {
	int sockfd;
	struct sockaddr_in addr;
};

int create_server(struct server_info *server) {
	int opt = 1;

	server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (server->sockfd == -1) {
		perror("socket");
		return -1;
	}

	if (setsockopt(server->sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
		perror("setsockopt");
		return -1;
	}

	server->addr.sin_family = AF_INET;
	server->addr.sin_addr.s_addr = INADDR_ANY;
	server->addr.sin_port = htons(PORT);

	if (bind(server->sockfd, (struct sockaddr *) &server->addr, sizeof(server->addr)) == -1) {
		perror("bind");
		return -1;
	}

	if (listen(server->sockfd, MAX_CLIENTS) == -1) {
		perror("listen");
		return -1;
	}

	return 0;
}

int accept_client(struct server_info *server, struct client_info *client) {
	socklen_t len = sizeof(client->addr);

	client->sockfd = accept(server->sockfd, (struct sockaddr *) &client->addr, &len);
	if (client->sockfd == -1) {
		perror("accept");
		return -1;
	}

	return 0;
}

void handle_client(struct client_info *client) {
	char buffer[1024];

	while (1) {
		memset(buffer, 0, sizeof(buffer));

		if (recv(client->sockfd, buffer, sizeof(buffer), 0) == -1) {
			perror("recv");
			break;
		}

		printf("Client: %s\n", buffer);

		if (strcmp(buffer, "exit") == 0) {
			break;
		}

		if (send(client->sockfd, buffer, strlen(buffer) + 1, 0) == -1) {
			perror("send");
			break;
		}
	}

	close(client->sockfd);
}

int main() {
	struct server_info server;
	struct client_info client;

	if (create_server(&server) == -1) {
		return -1;
	}

	while (1) {
		if (accept_client(&server, &client) == -1) {
			continue;
		}

		handle_client(&client);
	}

	close(server.sockfd);

	return 0;
}