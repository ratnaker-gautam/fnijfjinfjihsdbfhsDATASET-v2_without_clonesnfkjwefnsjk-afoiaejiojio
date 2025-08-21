//Falcon-180B DATASET v1.0 Category: Chat server ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Chat server started on port 5000\n");

    char buffer[BUFFER_SIZE];
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char ip_address[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &server_addr.sin_addr, ip_address, sizeof(ip_address));
        printf("Connection from %s\n", ip_address);

        send(client_socket, "Welcome to the chat server!", strlen("Welcome to the chat server!"), 0);

        char *username = (char *) malloc(1024);
        if (username == NULL) {
            printf("Error allocating memory\n");
            close(client_socket);
            continue;
        }

        memset(username, 0, 1024);
        sprintf(username, "Client %d", client_socket);

        send(client_socket, "Enter your name: ", strlen("Enter your name: "), 0);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
            printf("Client disconnected\n");
            close(client_socket);
            free(username);
            continue;
        }

        strcpy(username, buffer);
        send(client_socket, "Welcome, ", strlen("Welcome, "), 0);
        send(client_socket, username, strlen(username), 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                free(username);
                break;
            }

            send(client_socket, "Client: ", strlen("Client: "), 0);
            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    close(server_socket);
    return 0;
}