//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_MSG_SIZE 1024

char *enthusiastic_messages[] = {
    "YOU GOT THIS!",
    "YOU ARE A ROCKSTAR!",
    "YOU ARE AWESOME!",
    "YOU ARE INVINCIBLE!",
    "YOU CAN DO ANYTHING YOU SET YOUR MIND TO!",
    "YOU ARE BRILLIANT!",
    "YOU ARE AMAZING!",
    "YOU ARE UNSTOPPABLE!",
    "YOU ARE THE BEST!",
    "YOU ARE A SUPERSTAR!"
};

int main() {
    // Create a socket for the server to listen on.
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the server's address and port.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(server_sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    int client_sockfd = accept(server_sockfd, NULL, NULL);
    if (client_sockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Send an enthusiastic message to the client.
    char *msg = enthusiastic_messages[rand() % 10];
    if (send(client_sockfd, msg, strlen(msg), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the client socket.
    if (close(client_sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    // Close the server socket.
    if (close(server_sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}