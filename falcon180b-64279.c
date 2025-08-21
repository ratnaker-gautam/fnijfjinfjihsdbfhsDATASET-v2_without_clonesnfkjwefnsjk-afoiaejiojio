//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_LENGTH 1024
#define SERVER_ADDRESS "127.0.0.1"
#define SERVER_PORT 8080

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char request[MAX_REQUEST_LENGTH];
    char response[MAX_REQUEST_LENGTH];

    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(client_socket);
        exit(1);
    }

    while (TRUE) {
        memset(request, 0, MAX_REQUEST_LENGTH);
        memset(response, 0, MAX_REQUEST_LENGTH);

        printf("Enter request: ");
        fgets(request, MAX_REQUEST_LENGTH, stdin);

        send(client_socket, request, strlen(request), 0);

        recv(client_socket, response, MAX_REQUEST_LENGTH, 0);

        printf("Response: %s\n", response);
    }

    close(client_socket);
    return 0;
}