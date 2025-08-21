//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

typedef struct client {
    int sockfd;
    char username[32];
    int is_connected;
} client;

client clients[MAX_CLIENTS];
int num_clients = 0;

void handle_connection(int sockfd) {
    char buffer[MAX_MSG_SIZE];
    int n;

    n = read(sockfd, buffer, MAX_MSG_SIZE);
    if (n < 0) {
        perror("Error reading from client");
        close(sockfd);
        return;
    }

    buffer[n] = '\0';
    printf("Received message from client: %s\n", buffer);

    if (strncmp(buffer, "CONNECT", 7) == 0) {
        char username[32];
        sscanf(buffer, "CONNECT %s", username);

        int i;
        for (i = 0; i < num_clients; i++) {
            if (strcmp(clients[i].username, username) == 0) {
                break;
            }
        }

        if (i < num_clients) {
            // Username already exists
            send(sockfd, "ERROR: Username already exists", 27, 0);
        } else {
            // Add new client to list
            clients[num_clients].sockfd = sockfd;
            strcpy(clients[num_clients].username, username);
            clients[num_clients].is_connected = 1;
            num_clients++;

            // Send welcome message
            send(sockfd, "Welcome to the chat server!", 27, 0);
        }
    } else if (strncmp(buffer, "MESSAGE", 7) == 0) {
        char message[MAX_MSG_SIZE];
        sscanf(buffer, "MESSAGE %s", message);

        // Broadcast message to all connected clients
        int i;
        for (i = 0; i < num_clients; i++) {
            if (clients[i].is_connected) {
                send(clients[i].sockfd, message, strlen(message), 0);
            }
        }
    } else if (strncmp(buffer, "DISCONNECT", 10) == 0) {
        // Remove client from list
        int i;
        for (i = 0; i < num_clients; i++) {
            if (clients[i].sockfd == sockfd) {
                clients[i].is_connected = 0;
                num_clients--;
                break;
            }
        }

        // Close client socket
        close(sockfd);
    }
}

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        return 1;
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error on accept");
            continue;
        }

        printf("New client connected from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        handle_connection(newsockfd);
    }

    close(sockfd);
    return 0;
}