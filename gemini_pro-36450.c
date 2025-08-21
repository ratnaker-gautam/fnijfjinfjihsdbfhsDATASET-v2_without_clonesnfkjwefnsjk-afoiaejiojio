//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_MSG_SIZE 1024

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[MAX_MSG_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error on accept");
            exit(EXIT_FAILURE);
        }

        bzero(buffer, MAX_MSG_SIZE);
        read(newsockfd, buffer, MAX_MSG_SIZE);

        char *cmd = strtok(buffer, " ");
        char *arg = strtok(NULL, " ");

        if (strcmp(cmd, "toggle") == 0) {
            // Toggle the light
            printf("Toggling the light\n");
        } else if (strcmp(cmd, "on") == 0) {
            // Turn on the light
            printf("Turning on the light\n");
        } else if (strcmp(cmd, "off") == 0) {
            // Turn off the light
            printf("Turning off the light\n");
        } else {
            // Unknown command
            printf("Unknown command: %s\n", cmd);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}