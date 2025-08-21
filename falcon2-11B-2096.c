//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        return 1;
    }

    clilen = sizeof(cli_addr);
    portno = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (portno < 0) {
        perror("accept failed");
        return 1;
    }

    printf("Connected with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        bzero(buffer, sizeof(buffer));
        clilen = read(portno, buffer, sizeof(buffer));
        if (clilen < 0) {
            perror("reading from socket failed");
            return 1;
        }

        printf("Client: %s\n", buffer);
        bzero(buffer, sizeof(buffer));
        clilen = write(portno, buffer, sizeof(buffer));
        if (clilen < 0) {
            perror("writing to socket failed");
            return 1;
        }
        printf("Sent: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}