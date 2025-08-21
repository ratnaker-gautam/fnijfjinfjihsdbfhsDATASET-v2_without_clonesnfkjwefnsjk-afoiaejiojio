//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define PORT 8080

void die(const char *s) {
    perror(s);
    exit(EXIT_FAILURE);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        die("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        die("bind failed");
    }

    if (listen(sockfd, 10) == -1) {
        die("listen");
    }

    return sockfd;
}

void handle_client(int client_socket) {
    char buffer[MAX_LINE];
    send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, MAX_LINE, 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Received message: %s", buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
}

int main() {
    int server_socket = create_socket(PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            die("accept");
        }

        printf("New client connected\n");
        handle_client(client_socket);
    }

    return 0;
}