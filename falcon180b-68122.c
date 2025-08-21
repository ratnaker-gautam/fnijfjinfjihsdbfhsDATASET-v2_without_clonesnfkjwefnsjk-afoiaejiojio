//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int sock, newsock, maxi, addrlen, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        printf("socket failed");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(0);
    }

    listen(sock, 5);

    printf("Server listening...\n");

    while (1) {
        addrlen = sizeof(cli_addr);
        newsock = accept(sock, (struct sockaddr *)&cli_addr, &addrlen);

        if (newsock < 0) {
            printf("accept failed");
            exit(0);
        }

        printf("New connection\n");

        while (1) {
            bzero(buffer, MAX);

            valread = read(newsock, buffer, MAX);

            if (valread < 0) {
                printf("read failed");
                exit(0);
            }

            if (valread == 0) {
                printf("Connection closed\n");
                break;
            }

            buffer[valread] = '\0';

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                break;
            }

            send(newsock, buffer, strlen(buffer), 0);
        }

        close(newsock);
    }

    return 0;
}