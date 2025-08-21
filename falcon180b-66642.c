//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

void error(const char* msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char* argv[]) {
    int server_socket;
    int client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    char buffer[BUFFER_SIZE];

    if (argc!= 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);
    server_addr.sin_port = htons(SERVER_PORT);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("socket");
    }

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error("bind");
    }

    if (listen(server_socket, 5) == -1) {
        error("listen");
    }

    printf("Server is listening on IP %s and port %d\n", argv[1], SERVER_PORT);

    while (1) {
        socklen_t client_size;
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_size)) == -1) {
            error("accept");
        }

        printf("Client connected with IP %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char* message = "Welcome to the server!";
        send(client_socket, message, strlen(message), 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            printf("Client sent: %s\n", buffer);

            char* response = "Echo: ";
            strcat(response, buffer);
            send(client_socket, response, strlen(response), 0);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}