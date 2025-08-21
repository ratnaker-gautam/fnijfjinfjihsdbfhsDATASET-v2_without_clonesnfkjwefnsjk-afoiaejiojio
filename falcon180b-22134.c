//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

int main() {
    int master_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addr_len, opt = 1;
    char buffer[BUFFER_SIZE];

    printf("Creating socket...\n");
    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Setting options on socket...\n");
    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    printf("Binding socket...\n");
    if (bind(master_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Listening on socket...\n");
    if (listen(master_socket, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Accepting connections...\n");
    while (1) {
        addr_len = sizeof(client_addr[0]);
        if ((client_socket[0] = accept(master_socket, (struct sockaddr*)&client_addr[0], &addr_len)) < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

        for (int i = 1; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = client_socket[0];
                break;
            }
        }
    }

    return 0;
}