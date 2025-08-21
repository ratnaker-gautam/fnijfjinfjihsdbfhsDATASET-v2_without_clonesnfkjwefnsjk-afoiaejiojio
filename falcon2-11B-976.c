//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, numBytes, client_sockfd, portno, clilen, i, j;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create a socket for client
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    portno = 0;
    while (1) {
        if ((client_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }
        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        // Receive data from client
        if ((numBytes = recv(client_sockfd, buffer, 255, 0)) < 0) {
            perror("ERROR on recv");
            exit(EXIT_FAILURE);
        }

        // Process the received data
        printf("Received data: %s\n", buffer);

        // Send data back to client
        sprintf(buffer, "Pong!");
        if ((numBytes = send(client_sockfd, buffer, strlen(buffer), 0)) < 0) {
            perror("ERROR on send");
            exit(EXIT_FAILURE);
        }
        printf("Sent data: %s\n", buffer);

        // Close the connection
        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}