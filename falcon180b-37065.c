//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Server is listening on port %d\n", portno);

    while (1) {
        // Accept incoming connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Receive message from client
        while (1) {
            bzero(buffer, BUFFER_SIZE);
            n = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (n <= 0) {
                printf("Error receiving message\n");
                exit(1);
            }

            printf("Message received: %s\n", buffer);

            // Send response to client
            if (strncmp(buffer, "exit", 4) == 0) {
                printf("Client requested exit\n");
                close(newsockfd);
                break;
            } else {
                send(newsockfd, "Message received\n", strlen("Message received\n"), 0);
            }
        }
    }

    close(sockfd);
    return 0;
}