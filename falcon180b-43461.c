//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 100

int main(int argc, char *argv[]) {
    int sd, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd < 0) {
        printf("socket failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    if (listen(sd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(0);
    }

    printf("Server is waiting for client request...\n");

    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));

        new_sd = accept(sd, (struct sockaddr *) &cli_addr, sizeof(cli_addr));

        if (new_sd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("New client connected\n");

        while (TRUE) {
            bzero(buffer, sizeof(buffer));

            if (recv(new_sd, buffer, MAX_LINE, 0) <= 0) {
                printf("disconnected\n");
                close(new_sd);
                break;
            }

            printf("Received string: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                printf("Client said bye, closing connection\n");
                break;
            }

            send(new_sd, buffer, strlen(buffer), 0);
        }
    }

    close(sd);

    return 0;
}