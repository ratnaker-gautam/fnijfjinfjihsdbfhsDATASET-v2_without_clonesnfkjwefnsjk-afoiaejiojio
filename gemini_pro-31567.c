//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define MAX_CONNECTIONS 10
#define MAX_MSG_SIZE 1024

struct client_info {
	int sockfd;
	struct sockaddr_in addr;
	char name[MAX_MSG_SIZE];
};

int main(int argc, char **argv) {
	int sockfd, newsockfd, i, j;
	struct sockaddr_in serv_addr, cli_addr;
	char buffer[MAX_MSG_SIZE];
	socklen_t clilen;
	struct client_info clients[MAX_CONNECTIONS];

	// Create a TCP socket
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		perror("ERROR opening socket");
		exit(1);
	}

	// Set the server address
	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = INADDR_ANY;
	serv_addr.sin_port = htons(PORT);

	// Bind the socket to the server address
	if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
		perror("ERROR on binding");
		exit(1);
	}

	// Listen for incoming connections
	if (listen(sockfd, MAX_CONNECTIONS) < 0) {
		perror("ERROR on listen");
		exit(1);
	}

	// Initialize the client info array
	for (i = 0; i < MAX_CONNECTIONS; i++) {
		clients[i].sockfd = -1;
	}

	// Main loop: accept new connections and handle messages
	while (1) {
		// Accept a new connection
		clilen = sizeof(cli_addr);
		newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
		if (newsockfd < 0) {
			perror("ERROR on accept");
			continue;
		}

		// Find an empty slot in the client info array
		for (i = 0; i < MAX_CONNECTIONS; i++) {
			if (clients[i].sockfd == -1) {
				break;
			}
		}

		// If there are no empty slots, close the new connection
		if (i == MAX_CONNECTIONS) {
			printf("ERROR: Too many connections\n");
			close(newsockfd);
			continue;
		}

		// Get the client's name and add them to the client info array
		memset(buffer, 0, sizeof(buffer));
		recv(newsockfd, buffer, MAX_MSG_SIZE, 0);
		strcpy(clients[i].name, buffer);
		clients[i].sockfd = newsockfd;
		clients[i].addr = cli_addr;

		// Send a welcome message to the new client
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "Welcome to the chat server, %s!", clients[i].name);
		send(newsockfd, buffer, strlen(buffer), 0);

		// Broadcast the new client's name to all other clients
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "%s has joined the chat", clients[i].name);
		for (j = 0; j < MAX_CONNECTIONS; j++) {
			if (clients[j].sockfd != -1 && clients[j].sockfd != newsockfd) {
				send(clients[j].sockfd, buffer, strlen(buffer), 0);
			}
		}

		// Handle messages from the new client
		while (1) {
			memset(buffer, 0, sizeof(buffer));
			recv(newsockfd, buffer, MAX_MSG_SIZE, 0);
			if (strcmp(buffer, "/quit") == 0) {
				break;
			}

			// Broadcast the message to all other clients
			for (j = 0; j < MAX_CONNECTIONS; j++) {
				if (clients[j].sockfd != -1 && clients[j].sockfd != newsockfd) {
					send(clients[j].sockfd, buffer, strlen(buffer), 0);
				}
			}
		}

		// Close the client's connection and remove them from the client info array
		close(newsockfd);
		for (j = 0; j < MAX_CONNECTIONS; j++) {
			if (clients[j].sockfd == newsockfd) {
				clients[j].sockfd = -1;
				memset(clients[j].name, 0, sizeof(clients[j].name));
			}
		}

		// Broadcast the client's departure to all other clients
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "%s has left the chat", clients[i].name);
		for (j = 0; j < MAX_CONNECTIONS; j++) {
			if (clients[j].sockfd != -1) {
				send(clients[j].sockfd, buffer, strlen(buffer), 0);
			}
		}
	}

	// Close the server socket
	close(sockfd);

	return 0;
}