//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define PORT 8080
#define IP "127.0.0.1"

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(IP);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Firewall listening on %s:%d\n", IP, PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char buffer[MAX_DATA_SIZE];
        memset(buffer, 0, MAX_DATA_SIZE);

        int bytes_received = recv(client_socket, buffer, MAX_DATA_SIZE, 0);
        if (bytes_received == -1) {
            printf("Error receiving data\n");
            close(client_socket);
            continue;
        }

        printf("Received data: %s\n", buffer);

        if (strstr(buffer, "attack")!= NULL) {
            printf("Attack detected. Closing connection.\n");
            send(client_socket, "Connection closed due to detected attack.", strlen("Connection closed due to detected attack."), 0);
            close(client_socket);
        } else {
            send(client_socket, "Data received successfully.", strlen("Data received successfully."), 0);
            close(client_socket);
        }
    }

    return 0;
}