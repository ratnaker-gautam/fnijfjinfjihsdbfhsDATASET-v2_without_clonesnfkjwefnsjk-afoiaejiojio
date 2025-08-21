//Falcon-180B DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define IP "127.0.0.1"

int main() {
    int socket_fd, client_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);
    int opt = 1;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP);
    server_addr.sin_port = htons(PORT);

    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Binding failed\n");
        exit(1);
    }

    if (listen(socket_fd, 5) == -1) {
        printf("Listening failed\n");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (client_socket_fd == -1) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket_fd, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Disconnected\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            int bytes_sent = send(client_socket_fd, buffer, strlen(buffer), 0);
            if (bytes_sent <= 0) {
                printf("Failed to send message\n");
                break;
            }
        }

        close(client_socket_fd);
    }

    close(socket_fd);
    return 0;
}