//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, new_sockfd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    char *message = "Hello from the peaceful server!\n";

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Preparing the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listening for incoming connections
    if (listen(sockfd, 3) < 0) {
        error("listen");
    }

    printf("Peaceful server is running on port %d\n", PORT);

    while (1) {
        // Accepting an incoming connection
        if ((new_sockfd = accept(sockfd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("accept");
        }

        // Reading the message from client and sending a response
        read(new_sockfd, buffer, BUFFER_SIZE);
        printf("Message received: %s", buffer);

        send(new_sockfd, message, strlen(message), 0);
        printf("Message sent: %s\n", message);

        // Closing the connection
        close(new_sockfd);
    }

    return 0;
}