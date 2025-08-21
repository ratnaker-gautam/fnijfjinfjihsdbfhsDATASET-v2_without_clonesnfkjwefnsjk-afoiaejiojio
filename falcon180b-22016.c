//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, clilen, ret;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    ret = bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
        if (newsockfd == -1) {
            printf("Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        ret = send(newsockfd, "Welcome to the Internet Speed Test Application!", strlen("Welcome to the Internet Speed Test Application! "), 0);
        if (ret == -1) {
            printf("Error sending data\n");
            exit(EXIT_FAILURE);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            ret = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (ret == 0) {
                printf("Client disconnected\n");
                break;
            } else if (ret == -1) {
                printf("Error receiving data\n");
                exit(EXIT_FAILURE);
            }

            printf("Received data: %s\n", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}