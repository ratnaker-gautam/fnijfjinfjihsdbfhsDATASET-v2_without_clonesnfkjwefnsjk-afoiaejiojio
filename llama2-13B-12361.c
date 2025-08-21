//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Listening for connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (getpeername(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("Getpeername failed");
        exit(EXIT_FAILURE);
    }

    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, sizeof(ip_str));
    printf("Client IP: %s\n", ip_str);

    int port = ntohs(client_addr.sin_port);
    if (port < 0 || port > PORT_RANGE) {
        printf("Invalid port %d\n", port);
        exit(EXIT_FAILURE);
    }

    printf("Client Port: %d\n", port);

    char *command = "Hello, world!";
    send(client_sock, command, strlen(command), 0);

    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Received message: %s\n", buffer);

    close(client_sock);

    return 0;
}