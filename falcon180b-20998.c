//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

int main() {
    int sockfd, newsockfd, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *) 1, sizeof(int));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        printf("\nWaiting for connection...\n");

        sd = accept(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr));

        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("\nConnection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, MAX);
            printf("\nEnter message: ");
            fgets(buffer, MAX, stdin);

            if (send(sd, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                perror("send");
                exit(EXIT_FAILURE);
            }

            memset(buffer, 0, MAX);

            if ((valread = read(sd, buffer, MAX)) <= 0) {
                if (valread == 0)
                    printf("\nConnection closed by peer\n");
                else
                    perror("read");

                close(sd);
                break;
            }

            printf("\nReceived message: %s", buffer);
        }
    }

    return 0;
}