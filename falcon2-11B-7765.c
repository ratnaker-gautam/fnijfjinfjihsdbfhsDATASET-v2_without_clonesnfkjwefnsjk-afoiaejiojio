//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port 8080...\n");

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept a connection
        if ((n = accept(sockfd, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connected to %s\n", inet_ntoa(serv_addr.sin_addr));

        // Receive data from the client
        if ((n = recv(n, buffer, 1024, 0)) < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received from client: %s\n", buffer);

        // Send data back to the client
        if ((n = send(n, "Hello, client!\n", 20, 0)) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        close(n);
    }

    return 0;
}