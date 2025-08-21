//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int addrlen = sizeof(client_addr);
    int opt = 1;
    int client_count = 0;

    srand(time(NULL));
    printf("Server started on port %d\n", PORT);

    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Client %d connected\n", ++client_count);

        send(client_sock, "Welcome to the game!\n", strlen("Welcome to the game!\n"), 0);

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(client_sock, buffer, BUF_SIZE, 0);

            if (bytes_received == 0) {
                printf("Client %d disconnected\n", client_count);
                close(client_sock);
                break;
            }

            if (bytes_received > 0) {
                printf("Client %d: %s\n", client_count, buffer);
            }
        }
    }

    close(listen_sock);
    return 0;
}