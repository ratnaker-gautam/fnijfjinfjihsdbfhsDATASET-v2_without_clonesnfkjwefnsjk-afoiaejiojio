//Code Llama-13B DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int sockfd, new_sockfd, numbytes;
    char buffer[BUF_SIZE];
    struct sockaddr_in address, client_address;
    socklen_t client_address_len = sizeof(client_address);

    // create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // bind the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // accept incoming connections
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_address, &client_address_len);
        if (new_sockfd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // read incoming data
        numbytes = recv(new_sockfd, buffer, BUF_SIZE, 0);
        if (numbytes < 0) {
            perror("Error reading from socket");
            exit(1);
        }

        // send response to client
        if (send(new_sockfd, "Hello, client!\n", 14, 0) < 0) {
            perror("Error sending data");
            exit(1);
        }

        // close the socket
        close(new_sockfd);
    }

    return 0;
}