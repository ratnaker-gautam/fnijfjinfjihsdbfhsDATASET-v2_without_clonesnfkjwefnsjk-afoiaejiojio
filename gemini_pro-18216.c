//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

// Structure to store client information
typedef struct client {
    int sockfd;
    char name[256];
} client_t;

// Array of clients
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function to handle client connections
void handle_client(int sockfd) {
    char buffer[256];
    int n;

    // Receive the client's name
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        perror("recv");
        close(sockfd);
        return;
    }

    // Add the client to the array of clients
    clients[num_clients].sockfd = sockfd;
    strcpy(clients[num_clients].name, buffer);
    num_clients++;

    // Broadcast the new client's name to all other clients
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd != sockfd) {
            sprintf(buffer, "%s has joined the chat", clients[num_clients].name);
            send(clients[i].sockfd, buffer, strlen(buffer), 0);
        }
    }

    // Receive messages from the client and broadcast them to all other clients
    while (1) {
        n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n <= 0) {
            perror("recv");
            close(sockfd);
            return;
        }

        // Broadcast the message to all other clients
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].sockfd != sockfd) {
                sprintf(buffer, "%s: %s", clients[num_clients].name, buffer);
                send(clients[i].sockfd, buffer, strlen(buffer), 0);
            }
        }
    }
}

int main() {
    int sockfd, newsockfd, port;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        // Handle the client connection in a separate thread
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void *) handle_client, (void *) newsockfd) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Close the server socket
    close(sockfd);

    return 0;
}