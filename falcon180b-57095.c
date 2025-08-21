//Falcon-180B DATASET v1.0 Category: Firewall ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_CLIENTS 10
#define SERVER_PORT 8080

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int addrlen;
    int opt = 1;
    int client_socket[MAX_CLIENTS];
    int max_clients = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", SERVER_PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (new_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i < max_clients; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_clients++;
                break;
            }
        }

        if (max_clients == MAX_CLIENTS) {
            send(new_socket, "Server is full\n", strlen("Server is full\n"), 0);
            close(new_socket);
        }
    }

    return 0;
}