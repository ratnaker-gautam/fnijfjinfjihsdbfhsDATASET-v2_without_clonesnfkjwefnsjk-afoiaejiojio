//Falcon-180B DATASET v1.0 Category: Firewall ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFLEN 1024

int main() {
    int sock, newsock, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFLEN];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        fprintf(stderr, "socket failed");
        exit(1);
    }

    portno = 8080;

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)1, sizeof(int));

    bzero((char *)&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "bind failed");
        exit(1);
    }

    printf("Server is listening on port %d\n", portno);

    listen(sock, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);

        if (newsock < 0) {
            fprintf(stderr, "accept failed");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            memset(buffer, 0, BUFLEN);

            if (recv(newsock, buffer, BUFLEN, 0) < 0) {
                fprintf(stderr, "recv failed");
                exit(1);
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            send(newsock, "ACK", strlen("ACK"), 0);
        }

        close(newsock);
    }

    close(sock);

    return 0;
}