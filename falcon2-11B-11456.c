//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, valread, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept a connection
        cli_addr.sin_family = AF_INET;
        valread = sizeof(cli_addr);
        if ((len = accept(sockfd, (struct sockaddr *)&cli_addr, &valread)) < 0) {
            perror("Error on accept");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        printf("Connection from: %s\n", inet_ntoa(cli_addr.sin_addr));
        printf("Ready to receive data...\n");
        bzero(buf, sizeof(buf));
        valread = read(sockfd, buf, sizeof(buf));
        if (valread < 0) {
            perror("Error reading from socket");
            exit(EXIT_FAILURE);
        }
        printf("Received data: %s\n", buf);

        // Send data to client
        bzero(buf, sizeof(buf));
        snprintf(buf, sizeof(buf), "Thank you for connecting. %s", inet_ntoa(cli_addr.sin_addr));
        valread = write(sockfd, buf, strlen(buf));
        if (valread < 0) {
            perror("Error writing to socket");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(sockfd);
        printf("Connection closed.\n");
    }

    return 0;
}