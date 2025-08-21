//Falcon-180B DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_size, new_socket;
    char buffer[BUFFER_SIZE];
    int max_clients = 0;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        fprintf(stderr, "Error listening on socket\n");
        exit(1);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            fprintf(stderr, "Error accepting connection\n");
            continue;
        }

        if (max_clients >= MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_socket);
            continue;
        }

        max_clients++;
        printf("New client connected (%s:%d)\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(new_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                fprintf(stderr, "Client disconnected\n");
                break;
            }

            send(new_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
        max_clients--;
    }

    close(server_socket);
    return 0;
}