//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define BACKLOG 10
#define BUFSIZE 4096

int main(int argc, char *argv[]) {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Fill in sockaddr_in structure
    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to port 8000
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding to port\n");
        exit(1);
    }

    // Set socket to listening mode
    if (listen(sockfd, BACKLOG) < 0) {
        printf("Error listening for connections\n");
        exit(1);
    }

    while (1) {
        // Accept incoming connections
        int client_fd = accept(sockfd, NULL, NULL);
        if (client_fd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Allocate buffer for client data
        char buffer[BUFSIZE];
        bzero(buffer, BUFSIZE);

        // Receive data from client
        int nbytes = recv(client_fd, buffer, BUFSIZE - 1, 0);
        if (nbytes < 0) {
            printf("Error receiving data from client\n");
            exit(1);
        }

        // Send data back to client
        if (send(client_fd, buffer, nbytes, 0) < 0) {
            printf("Error sending data to client\n");
            exit(1);
        }

        // Close connection with client
        close(client_fd);
    }

    return 0;
}