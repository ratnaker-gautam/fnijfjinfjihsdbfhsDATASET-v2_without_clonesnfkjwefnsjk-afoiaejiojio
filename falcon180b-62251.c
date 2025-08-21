//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[MAX];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sock == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_sock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(client_sock, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        while (recv(client_sock, buffer, MAX, 0) > 0) {
            printf("Client: %s", buffer);
        }

        close(client_sock);
    }

    close(listen_sock);

    return 0;
}