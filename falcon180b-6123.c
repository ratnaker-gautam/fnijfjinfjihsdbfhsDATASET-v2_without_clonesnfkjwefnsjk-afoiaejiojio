//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    unsigned int cli_addr;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr_in;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket creation failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr_in);
    puts("Waiting for connection...");

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr_in, \
                    (socklen_t*)&clilen);

        if (sd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(cli_addr_in.sin_addr), ntohs(cli_addr_in.sin_port));

        while (1) {
            bzero(buffer, MAX);
            printf("Enter message: ");
            fgets(buffer, MAX, stdin);

            if (send(sd, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("send failed\n");
                exit(0);
            }

            valread = read(sd, buffer, MAX);

            if (valread <= 0) {
                printf("Connection closed by client\n");
                exit(0);
            }

            printf("Received message from client: %s\n", buffer);
        }
    }

    return 0;
}