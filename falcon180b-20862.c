//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX 100

int main() {
    int sd, client_sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int len;

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for connection...\n");
        len = sizeof(cli_addr);
        client_sd = accept(sd, (struct sockaddr *)&cli_addr, &len);

        if (client_sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted\n");

        while (1) {
            bzero(buffer, MAX);

            if (recv(client_sd, buffer, MAX, 0) == 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Received data: %s\n", buffer);

            if (send(client_sd, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                perror("send");
            }
        }

        close(client_sd);
    }

    return 0;
}