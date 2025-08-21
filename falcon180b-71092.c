//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if(listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    int client_sockets[MAX_CLIENTS];
    int num_clients = 0;

    while(1) {
        int new_socket = accept(server_socket, NULL, NULL);
        if(new_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if(num_clients == MAX_CLIENTS) {
            send(new_socket, "Server is full\n", strlen("Server is full\n"), 0);
            close(new_socket);
            continue;
        }

        client_sockets[num_clients] = new_socket;
        num_clients++;

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);
        send(new_socket, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);
    }

    return 0;
}