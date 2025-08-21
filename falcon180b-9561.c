//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 80


int main(int argc, char *argv[]) {

    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {

        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client connected\n");

        while (1) {

            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error receiving data from client\n");
                break;
            }

            if (send(server_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data to server\n");
                break;
            }

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error receiving data from server\n");
                break;
            }

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data to client\n");
                break;
            }

        }

        close(client_socket);

    }

    close(server_socket);

    return 0;
}