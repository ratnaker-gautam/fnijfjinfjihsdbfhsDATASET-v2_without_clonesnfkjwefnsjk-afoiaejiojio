//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int opt = TRUE, sd, new_sd, max_sd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        printf("socket failed\n");
        exit(0);
    }

    setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    if (listen(sd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(0);
    }

    printf("Server is listening on port %d\n", PORT);

    addrlen = sizeof(cli_addr);
    while (TRUE) {
        new_sd = accept(sd, (struct sockaddr *)&cli_addr, &addrlen);
        if (new_sd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        if (max_sd < new_sd) {
            max_sd = new_sd;
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if (fork() == 0) {
            close(sd);
            dup2(new_sd, 0);
            dup2(new_sd, 1);
            dup2(new_sd, 2);

            execlp("ls", "ls", "-l", NULL);
            exit(0);
        }

        close(new_sd);
    }

    return 0;
}