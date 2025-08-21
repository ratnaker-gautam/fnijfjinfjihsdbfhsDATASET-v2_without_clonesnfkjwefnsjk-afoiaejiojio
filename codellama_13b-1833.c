//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: single-threaded
// tcp_server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char buffer[1024];
    int n, i;

    // create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // bind address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // accept incoming connections
    for (i = 0; i < MAX_CLIENTS; i++) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        // send message to client
        n = write(client_fd, "Hello, client!\n", 14);
        if (n < 0) {
            perror("write");
            exit(1);
        }

        // receive message from client
        n = read(client_fd, buffer, 1024);
        if (n < 0) {
            perror("read");
            exit(1);
        }

        printf("Received message from client: %s\n", buffer);

        // close connection
        close(client_fd);
    }

    // close socket
    close(server_fd);

    return 0;
}