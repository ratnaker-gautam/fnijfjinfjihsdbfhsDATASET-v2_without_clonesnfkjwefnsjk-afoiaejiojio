//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: complex
// Chat server example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024

int sock_fd;
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;

void handle_client(int client_fd) {
    char buf[BUF_SIZE];
    int n;
    while ((n = recv(client_fd, buf, BUF_SIZE, 0)) > 0) {
        printf("Received message: %s\n", buf);
        send(client_fd, buf, n, 0);
    }
    close(client_fd);
}

int main(int argc, char *argv[]) {
    int i;
    int client_fd;
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sock_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Chat server started on port %d\n", 1234);

    while (1) {
        client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_addr);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        handle_client(client_fd);
    }

    close(sock_fd);
    return 0;
}