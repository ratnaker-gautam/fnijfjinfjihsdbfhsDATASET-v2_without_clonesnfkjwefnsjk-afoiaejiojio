//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: creative
// A creative Socket programming example in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, clilen, n;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Initialize the server address struct
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 3);
    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    clilen = sizeof(cli_addr);
    new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (new_sockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Create a new thread for the connection
    printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
    while (1) {
        // Read data from the client
        bzero(buffer, BUF_SIZE);
        n = read(new_sockfd, buffer, BUF_SIZE);
        if (n < 0) {
            perror("Error reading from socket");
            exit(1);
        }

        // Print the data read
        printf("Received data: %s\n", buffer);

        // Send a response back to the client
        n = write(new_sockfd, "Hello, client!", 13);
        if (n < 0) {
            perror("Error writing to socket");
            exit(1);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}