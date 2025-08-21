//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: irregular
// Server program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Assign socket to a specific port number
    portno = 1234;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to a specific port number
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening...\n");

    while (1) {
        // Accept a connection from the client
        if ((n = accept(sockfd, (struct sockaddr *) NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the input from the client
        if (read(n, buffer, 1024) < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        // Calculate the factorial
        int num = atoi(buffer);
        int result = 1;
        for (int i = 2; i <= num; i++) {
            result *= i;
        }

        // Send the result back to the client
        write(n, &result, sizeof(int));

        // Close the connection
        close(n);
    }

    return 0;
}