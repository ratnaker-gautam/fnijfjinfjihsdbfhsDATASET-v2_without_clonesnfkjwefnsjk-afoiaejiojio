//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, valread, valwrite, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server's address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept the connection from the client
        if ((valread = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*)&n)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive the message from the client
        bzero(buffer, 1024);
        if ((n = recv(valread, buffer, 1024, 0)) < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Send a reply back to the client
        if ((n = send(valread, "Hello, World!\n", 13, 0)) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(valread);
    }

    // Clean up and exit
    close(sockfd);
    return 0;
}