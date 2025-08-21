//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 256

int main() {
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i, msg_len, client_addr_len;
    char msg[MAX_MSG_LEN], client_name[MAX_MSG_LEN];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr_len, &client_addr_len);
        if (newsockfd < 0) {
            perror("Error accepting client");
            continue;
        }

        // Get client name
        recv(newsockfd, client_name, MAX_MSG_LEN, 0);

        // Print client name
        printf("Client %s connected\n", client_name);

        // Receive message
        recv(newsockfd, msg, MAX_MSG_LEN, 0);

        // Print message
        printf("Client %s: %s\n", client_name, msg);

        // Send message back to client
        send(newsockfd, msg, msg_len, 0);

        // Close client connection
        close(newsockfd);
    }

    return 0;
}