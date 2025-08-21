//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

int main() {
    int sockfd, portno, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int yes = 1;

    char buffer[1024];
    char *command = "USER";
    char *response = "POP3 OK User authenticated\r\n";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("ERROR converting address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    if (write(sockfd, command, strlen(command)) < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    if (read(sockfd, buffer, sizeof(buffer)) < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    if (strcmp(buffer, response) == 0) {
        printf("User authenticated\n");
    } else {
        printf("Authentication failed\n");
    }

    return 0;
}