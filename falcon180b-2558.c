//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
    int client_socket, server_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(SERVER_PORT);

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if(listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        printf("Waiting for connection...\n");

        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, sizeof(client_addr));

        if(client_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while(1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

            if(bytes_received <= 0) {
                printf("Connection closed by client\n");
                close(client_socket);
                break;
            }

            printf("Received message: %s\n", buffer);

            char response[BUFFER_SIZE];
            strcat(response, "Server received: ");
            strcat(response, buffer);

            send(client_socket, response, strlen(response), 0);
        }
    }

    close(server_socket);
    return 0;
}