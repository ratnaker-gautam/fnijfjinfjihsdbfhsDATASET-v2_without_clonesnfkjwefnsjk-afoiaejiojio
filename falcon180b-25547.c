//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define BUF_SIZE 8192

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    int addrlen = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int n;

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind to port 8080
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Proxy server listening on port 8080\n");

    while (1) {
        // Accept incoming connection
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Forward data between client and server
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            n = recv(conn_fd, buffer, BUF_SIZE, 0);
            if (n <= 0) {
                if (n == 0)
                    printf("Client disconnected\n");
                else
                    perror("recv");
                break;
            }

            send(conn_fd, buffer, n, 0);
        }

        close(conn_fd);
    }

    return 0;
}