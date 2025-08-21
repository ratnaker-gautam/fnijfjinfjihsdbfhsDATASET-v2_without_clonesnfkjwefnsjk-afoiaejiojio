//Falcon2-11B DATASET v1.0 Category: Networking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, connfd, valread;
    struct sockaddr_in serverAddr, clientAddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    connfd = accept(sockfd, (struct sockaddr *)&clientAddr, &valread);

    if (connfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    printf("Connected to client with address: %s\n", inet_ntoa(clientAddr.sin_addr));

    while (1) {
        valread = recv(connfd, buffer, sizeof(buffer), 0);

        if (valread < 0) {
            perror("Error receiving data");
            exit(EXIT_FAILURE);
        }

        printf("Received data from client: %s\n", buffer);

        valread = send(connfd, buffer, sizeof(buffer), 0);

        if (valread < 0) {
            perror("Error sending data");
            exit(EXIT_FAILURE);
        }
    }

    close(sockfd);
    close(connfd);

    return 0;
}