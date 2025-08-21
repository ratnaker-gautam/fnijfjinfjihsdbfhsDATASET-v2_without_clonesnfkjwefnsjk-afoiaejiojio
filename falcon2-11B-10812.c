//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_MESSAGE_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_MESSAGE_SIZE];
    int opt = 1;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("ERROR opening socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    if (listen(sockfd, 3) < 0)
        error("ERROR on listening");

    portno = htons(serv_addr.sin_port);

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_port = portno;
        bzero((char *) &cli_addr, sizeof(cli_addr));

        if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &portno)) < 0)
            error("ERROR on accept");

        if ((n = recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0)) < 0)
            error("ERROR reading from socket");

        printf("Received: %s\n", buffer);

        if ((n = send(sockfd, "Thank you for connecting!", strlen("Thank you for connecting!"), 0)) < 0)
            error("ERROR writing to socket");

        close(sockfd);
    }

    return 0;
}