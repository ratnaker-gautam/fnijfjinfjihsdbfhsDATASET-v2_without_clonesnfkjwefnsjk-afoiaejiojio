//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];
    int i, j;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Fill in the server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(12345);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening for incoming connections...\n");

    for (;;) {
        // Accept a connection, blocking if no one is there
        if ((i = accept(sockfd, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s\n", inet_ntoa(serv_addr.sin_addr));

        // Receive data from the client
        memset(buffer, 0, sizeof(buffer));
        n = recv(i, buffer, sizeof(buffer), 0);

        printf("Received data: %s\n", buffer);

        // Send data back to the client
        strcpy(buffer, "ACK!");
        send(i, buffer, strlen(buffer), 0);

        // Close the connection
        close(i);
    }

    close(sockfd);

    return 0;
}