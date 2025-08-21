//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define PORT 8080

void dance_with_the_client(int sockfd) {
    char buffer[1024] = "Welcome to the wacky web server!";
    send(sockfd, buffer, sizeof(buffer), 0);

    char client_message[1024];
    recv(sockfd, client_message, sizeof(client_message), 0);

    printf("Client: %s\n", client_message);

    sprintf(buffer, "Your message: %s", client_message);
    send(sockfd, buffer, sizeof(buffer), 0);

    close(sockfd);
}

int main() {
    int sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Bind the socket to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    server_addr.sin_port = htons(PORT);
    server_addr.sin_family = AF_INET;
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1) {
        // Accept a client connection
        client_len = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        // Dance with the client
        if (new_sockfd >= 0) {
            dance_with_the_client(new_sockfd);
        } else {
            perror("Error accepting client connection");
        }
    }

    close(sockfd);

    return 0;
}