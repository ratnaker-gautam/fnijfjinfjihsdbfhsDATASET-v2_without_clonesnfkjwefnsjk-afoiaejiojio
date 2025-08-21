//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(const char* message);

int main(int argc, char** argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error_handling("socket failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
        return 2;
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        error_handling("listen failed");
        return 3;
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        socklen_t client_size;
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, &client_size);
        if (client_socket == -1) {
            error_handling("accept failed");
            continue;
        }

        send(client_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 55, 0);
        send(client_socket, "<html><body><h1>Welcome to Simple Web Server</h1></body></html>", 76, 0);

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(const char* message) {
    perror(message);
    exit(1);
}