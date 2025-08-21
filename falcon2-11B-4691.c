//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main() {
    // Creating a socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Specifying the host address and port number
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Binding the socket to the address
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval))) {
        perror("Error setting socket option");
        exit(EXIT_FAILURE);
    }
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listening on the socket
    if (listen(sockfd, 3) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    // Accepting incoming connections
    int clientfd;
    clientfd = accept(sockfd, NULL, NULL);
    if (clientfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Sending data to the client
    send(clientfd, "Hello, world!\n", 13, 0);

    // Receiving data from the client
    char buf[256];
    recv(clientfd, buf, 255, 0);
    printf("Received: %s\n", buf);

    // Closing the socket
    close(clientfd);
    close(sockfd);

    return 0;
}