//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOST_LEN 50
#define MAX_PORTS 65536

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(80),
        .sin_addr.s_addr = INADDR_ANY
    };

    int num_ports = 100;
    int port_range[num_ports];

    for (int i = 0; i < num_ports; i++) {
        port_range[i] = htons(i + 1);
    }

    int connected_sockets = 0;

    for (int i = 0; i < num_ports; i++) {
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket failed");
            continue;
        }

        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = port_range[i],
            .sin_addr.s_addr = INADDR_ANY
        };

        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        printf("Client connected on port %d\n", ntohs(client_addr.sin_port));
        connected_sockets++;

        char buffer[256];
        recv(client_sock, buffer, 256, 0);
        printf("Received message from client: %s\n", buffer);

        send(client_sock, "Hello, client!", 13, 0);

        close(client_sock);
    }

    printf("Total connected sockets: %d\n", connected_sockets);

    close(sock);
    return 0;
}