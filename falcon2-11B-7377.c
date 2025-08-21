//Falcon2-11B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, valread;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error in binding socket");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0) {
            perror("Error in accepting connection");
            exit(EXIT_FAILURE);
        }

        valread = read(sockfd, buffer, sizeof(buffer));
        if (valread < 0) {
            perror("Error in reading from socket");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);

        valread = write(sockfd, "ACK!", sizeof("ACK!"));
        if (valread < 0) {
            perror("Error in writing to socket");
            exit(EXIT_FAILURE);
        }

        close(sockfd);
    }

    return 0;
}