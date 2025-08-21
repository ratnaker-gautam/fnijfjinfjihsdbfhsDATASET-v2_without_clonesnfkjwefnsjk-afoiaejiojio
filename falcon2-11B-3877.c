//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the address struct
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the address to the socket
    if (bind(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Waiting for connections...\n");
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    int new_socket = accept(sockfd, (struct sockaddr*) &client_addr, &addrlen);
    if (new_socket < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    char buffer[256];
    int bytes_read = read(new_socket, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }
    printf("Received %d bytes: %s\n", bytes_read, buffer);

    close(new_socket);

    return 0;
}