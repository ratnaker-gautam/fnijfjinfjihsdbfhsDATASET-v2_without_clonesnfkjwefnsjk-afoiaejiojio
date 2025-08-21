//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAX 1024

void error(char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {

    int listen_sock, client_sock;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[MAX];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sock == 0)
        error("Socket failed");

    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    if (listen(listen_sock, 5) < 0)
        error("listen");

    while (1) {

        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(0);

        socklen_t addr_size = sizeof(cli_addr);

        client_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, &addr_size);

        if (client_sock < 0)
            error("accept");

        send(client_sock, "Welcome to the server\n", 21, 0);

        while ((recv(client_sock, buffer, MAX, 0)) > 0) {

            send(client_sock, buffer, strlen(buffer), 0);

        }

        close(client_sock);

    }

    return 0;
}