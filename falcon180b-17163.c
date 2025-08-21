//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error_handling("socket failed");

    portno = SERVER_PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        puts("Waiting for connection...");
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);
        if (sd < 0)
            error_handling("accept failed");

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            printf("Enter message: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            valread = write(sd, buffer, strlen(buffer));

            if (valread < 0)
                error_handling("write failed");

            if (strcmp(buffer, "bye") == 0) {
                close(sd);
                printf("Connection closed\n");
                break;
            }

            bzero(buffer, BUFFER_SIZE);
            i = read(sd, buffer, BUFFER_SIZE);

            if (i < 0)
                error_handling("read failed");

            if (i == 0) {
                printf("Connection closed\n");
                break;
            }

            printf("Received message: %s", buffer);
        }
    }

    close(sockfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}