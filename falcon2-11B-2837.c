//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 12345

void handle_client(int client_socket) {
    char buf[1024];
    int n;
    printf("Connected by client\n");

    while ((n = recv(client_socket, buf, sizeof(buf), 0)) > 0) {
        printf("Received: %s\n", buf);
        send(client_socket, buf, n, 0);
    }
    printf("Client disconnected\n");
    close(client_socket);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&opt);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }
        printf("Connection accepted\n");

        handle_client(client_fd);
    }

    close(server_fd);
    return 0;
}