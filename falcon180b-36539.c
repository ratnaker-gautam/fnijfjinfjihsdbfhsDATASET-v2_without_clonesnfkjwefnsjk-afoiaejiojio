//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_COMMAND_LENGTH 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[MAX_COMMAND_LENGTH];
    int client_count = 0;

    printf("Smart Home Light Control Server\n");
    printf("Port: %d\n", PORT);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        addrlen = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client %d connected\n", ++client_count);

        while (1) {
            memset(buffer, 0, MAX_COMMAND_LENGTH);
            if (recv(client_socket, buffer, MAX_COMMAND_LENGTH, 0) <= 0) {
                printf("Client %d disconnected\n", client_count);
                close(client_socket);
                break;
            }

            printf("Client %d sent command: %s\n", client_count, buffer);

            if (strncmp(buffer, "ON", 3) == 0) {
                printf("Light turned on\n");
            } else if (strncmp(buffer, "OFF", 4) == 0) {
                printf("Light turned off\n");
            } else {
                printf("Invalid command\n");
            }
        }
    }

    return 0;
}