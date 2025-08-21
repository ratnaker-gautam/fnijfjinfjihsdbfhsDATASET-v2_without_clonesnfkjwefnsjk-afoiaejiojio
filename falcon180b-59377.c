//Falcon-180B DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char* message);

int main(int argc, char* argv[]) {
    int opt = 1;
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        error_handling("socket failed");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        error_handling("listen failed");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int client_socket;

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            printf("Client disconnected\n");
            close(server_socket);
            exit(0);
        }

        printf("Received message: %s", buffer);

        client_socket = socket(AF_INET, SOCK_STREAM, 0);

        if (client_socket == -1) {
            error_handling("socket failed");
            exit(1);
        }

        struct sockaddr_in client_addr;
        socklen_t addr_size = sizeof(client_addr);
        getpeername(server_socket, (struct sockaddr*)&client_addr, &addr_size);

        if (connect(client_socket, (struct sockaddr*)&client_addr, sizeof(client_addr)) == -1) {
            error_handling("connect failed");
            exit(1);
        }

        if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
            error_handling("send failed");
            exit(1);
        }

        close(client_socket);
    }

    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(1);
}