//Falcon-180B DATASET v1.0 Category: Firewall ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUF_SIZE 1024

int main() {
    int listen_fd, conn_fd, client_sock[10];
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    int max_clients = 10;
    int i = 0;

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    // Listen on socket
    if (listen(listen_fd, 5) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    while (1) {
        printf("Waiting for connection...\n");
        if (i == max_clients) {
            printf("Maximum clients reached. Please try again later.\n");
            exit(1);
        }
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd < 0) {
            printf("Connection failed\n");
            exit(1);
        }
        client_sock[i] = conn_fd;
        printf("Connection established with client %d\n", i+1);
        i++;
    }

    return 0;
}