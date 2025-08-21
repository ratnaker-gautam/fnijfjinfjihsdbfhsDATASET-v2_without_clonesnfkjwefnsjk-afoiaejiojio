//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

struct sockaddr_in server_addr, client_addr;
int sock_fd, client_fd;

void init_server(void) {
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock_fd, 3);
}

void handle_client(int client_fd) {
    socklen_t client_len = sizeof(client_addr);
    getpeername(client_fd, (struct sockaddr *)&client_addr, &client_len);
    printf("Client connected from IP address: %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buffer[MAX_CLIENT_LENGTH];
    while (read(client_fd, buffer, MAX_CLIENT_LENGTH) > 0) {
        printf("Client message: %s\n", buffer);
        send(client_fd, "Hello, client!", 13, 0);
    }

    close(client_fd);
}

int main(int argc, char *argv[]) {
    init_server();

    while (1) {
        int client_fd = accept(sock_fd, NULL, NULL);
        handle_client(client_fd);
    }

    return 0;
}