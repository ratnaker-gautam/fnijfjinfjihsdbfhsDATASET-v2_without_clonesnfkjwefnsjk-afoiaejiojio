//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define SERVER_ADDRESS "localhost"
#define SERVER_PORT 80

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            printf("Error accepting client\n");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            if (send(server_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("Error sending data to server\n");
                exit(1);
            }

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Server disconnected\n");
                close(server_socket);
                break;
            }

            if (send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                printf("Error sending data to client\n");
                exit(1);
            }
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}