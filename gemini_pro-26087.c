//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_SIZE 1024

typedef struct client_info {
    int sockfd;
    struct sockaddr_in addr;
    pthread_t thread;
} client_info;

client_info clients[MAX_CLIENTS];
int num_clients = 0;

void *client_handler(void *arg) {
    client_info *client = (client_info *)arg;
    char message[MAX_MESSAGE_SIZE];

    while (1) {
        int len = recv(client->sockfd, message, MAX_MESSAGE_SIZE, 0);
        if (len <= 0) {
            break;
        }

        // Handle the message here
        // ...

        // Send the response back to the client
        send(client->sockfd, message, len, 0);
    }

    // Cleanup
    close(client->sockfd);
    pthread_exit(NULL);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        return -1;
    }

    // Accept incoming connections
    while (1) {
        addrlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new client thread
        if (num_clients < MAX_CLIENTS) {
            clients[num_clients].sockfd = newsockfd;
            clients[num_clients].addr = client_addr;
            pthread_create(&clients[num_clients].thread, NULL, client_handler, &clients[num_clients]);
            num_clients++;
        } else {
            // Reject the connection
            close(newsockfd);
        }
    }

    // Cleanup
    close(sockfd);
    return 0;
}