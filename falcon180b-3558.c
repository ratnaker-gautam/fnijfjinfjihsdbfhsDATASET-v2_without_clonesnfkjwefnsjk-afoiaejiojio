//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;
    char *message = "Wi-Fi Signal Strength Analyzer";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = SERVER_PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    while (1) {
        printf("Waiting for client connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        printf("Connection established with client: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            n = read(newsockfd, buffer, BUFFER_SIZE);
            if (n < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }
            if (n == 0) {
                printf("Client disconnected\n");
                break;
            }
            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, message) == 0) {
                printf("Wi-Fi signal strength analysis started\n");
                char *response = "Wi-Fi signal strength analysis completed successfully";
                send(newsockfd, response, strlen(response), 0);
            }
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}