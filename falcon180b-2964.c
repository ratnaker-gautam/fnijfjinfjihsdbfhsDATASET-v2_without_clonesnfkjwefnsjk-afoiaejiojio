//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT "8080"
#define MAX 100

int main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket failed");
        exit(0);
    }

    portno = atoi(PORT);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(0);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for connection...");

    while (1) {
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen)) < 0) {
            printf("accept failed");
            exit(0);
        }

        printf("Connection with %s established\n", inet_ntoa(cli_addr.sin_addr));

        sd = socket(AF_INET, SOCK_STREAM, 0);

        if (sd < 0) {
            printf("socket failed");
            exit(0);
        }

        connect(sd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        printf("Connected to %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buffer, MAX);
            printf("Enter message: ");
            fgets(buffer, MAX, stdin);

            send(sd, buffer, strlen(buffer), 0);

            bzero(buffer, MAX);
            valread = read(sd, buffer, MAX);

            if (valread == 0) {
                printf("Connection closed by server\n");
                break;
            }

            printf("Message from server: %s", buffer);
        }

        close(sd);
    }

    return 0;
}