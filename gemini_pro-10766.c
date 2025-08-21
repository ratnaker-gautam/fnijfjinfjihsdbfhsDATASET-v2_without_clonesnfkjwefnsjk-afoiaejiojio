//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 6000
#define BUFF_SIZE 1024

int main() {
    int sfd, cfd, n;
    char buff[BUFF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    cli_len = sizeof(cli_addr);
    cfd = accept(sfd, (struct sockaddr *)&cli_addr, &cli_len);
    if (cfd < 0) {
        perror("accept");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        memset(buff, 0, BUFF_SIZE);
        n = read(cfd, buff, BUFF_SIZE);
        if (n < 0) {
            perror("read");
            exit(1);
        } else if (n == 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received from client: %s", buff);

        memset(buff, 0, BUFF_SIZE);
        strcpy(buff, "Hello from server!");
        n = write(cfd, buff, strlen(buff));
        if (n < 0) {
            perror("write");
            exit(1);
        }
    }

    close(cfd);
    close(sfd);

    return 0;
}