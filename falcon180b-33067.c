//Falcon-180B DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFF_SIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addr_size, client_len;
    char buffer[BUFF_SIZE];

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port 8080\n");

    while (1) {
        memset(buffer, 0, BUFF_SIZE);
        addr_size = sizeof(client_addr[0]);
        if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addr_size)) < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }
        printf("Client connected\n");

        for (int i = 1; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = client_socket[0];
                client_len = sizeof(client_addr[i]);
                if (getsockname(client_socket[i], (struct sockaddr *)&client_addr[i], (socklen_t*)&client_len) == 0) {
                    printf("Client %d connected\n", i);
                }
                break;
            }
        }
    }

    return 0;
}