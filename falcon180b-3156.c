//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = 0;

        client_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if (client_sock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        send(client_sock, "Welcome to the server!\r\n", strlen("Welcome to the server!\r\n"), 0);

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            recv(client_sock, buffer, sizeof(buffer), 0);

            if (strcmp(buffer, "bye") == 0) {
                send(client_sock, "Goodbye!\r\n", strlen("Goodbye!\r\n"), 0);
                break;
            }

            send(client_sock, buffer, strlen(buffer), 0);
        }

        close(client_sock);
    }

    close(listen_sock);
    return 0;
}