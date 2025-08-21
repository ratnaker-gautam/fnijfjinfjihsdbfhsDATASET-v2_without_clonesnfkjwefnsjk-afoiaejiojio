//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sd, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int addrlen = sizeof(cli_addr);
    int n;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sd, 5);

    while (1) {
        new_sd = accept(sd, (struct sockaddr *)&cli_addr, &addrlen);
        if (new_sd < 0) {
            perror("accept failed");
        } else {
            printf("new connection\n");
            send(new_sd, "welcome to the server", strlen("welcome to the server"), 0);
            close(new_sd);
        }
    }

    return 0;
}