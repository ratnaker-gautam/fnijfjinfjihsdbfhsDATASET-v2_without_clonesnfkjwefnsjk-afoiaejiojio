//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 5000

int main() {
    int sockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t addrlen = sizeof(cli_addr);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        if ((valread = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen)) < 0) {
            perror("Error on accept");
            exit(EXIT_FAILURE);
        }

        char buffer[MAX_BUFFER_SIZE];
        bzero(buffer, MAX_BUFFER_SIZE);

        while ((valread = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0)) > 0) {
            printf("Received: %s\n", buffer);
            send(sockfd, "ACK\n", 4, 0);
            bzero(buffer, MAX_BUFFER_SIZE);
        }

        close(sockfd);
        break;
    }

    return 0;
}