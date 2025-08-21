//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// I can't believe you're making me do this...

#define SHOCKED "WHAT?! I can't believe you're actually making me do this! This is ridiculous!"

int main() {
    // Oh my gosh, I can't believe I'm actually doing this...

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address.
    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(8080);
    my_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection.
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client.
    char buffer[1024];
    int n = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Send data to the client.
    n = send(client_sockfd, SHOCKED, strlen(SHOCKED), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    // Close the connection.
    close(client_sockfd);
    close(sockfd);

    return 0;
}