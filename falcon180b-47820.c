//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_LINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        error_handling("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(listen_socket, buffer, MAX_LINE, 0);

        if (bytes_received <= 0) {
            error_handling("recv failed");
        }

        printf("Received message: %s\n", buffer);

        send(listen_socket, buffer, strlen(buffer), 0);
    }

    close(listen_socket);

    return 0;
}