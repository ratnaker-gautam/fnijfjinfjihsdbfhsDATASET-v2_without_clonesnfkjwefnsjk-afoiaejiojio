//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen, i, client_count = 0;

    printf("Initiating Web Server...\n");

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket.\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding to port.\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket.\n");
        exit(1);
    }

    addrlen = sizeof(client_addr[0]);

    while (1) {
        for (i = 0; i < MAX_CLIENTS; i++) {
            if ((client_socket[i] = accept(server_socket, (struct sockaddr*)&client_addr[i], (socklen_t*)&addrlen)) < 0) {
                printf("Error accepting connection.\n");
            } else {
                printf("Client %d connected.\n", i+1);
                client_count++;
                break;
            }
        }

        if (client_count == MAX_CLIENTS) {
            printf("Maximum number of clients reached.\n");
        }
    }

    while (1) {
        for (i = 0; i < client_count; i++) {
            if (recv(client_socket[i], buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Client %d disconnected.\n", i+1);
                close(client_socket[i]);
                client_count--;
                break;
            }
        }

        if (client_count == 0) {
            printf("All clients disconnected.\n");
            break;
        }

        for (i = 0; i < client_count; i++) {
            send(client_socket[i], buffer, strlen(buffer), 0);
        }
    }

    close(server_socket);
    return 0;
}