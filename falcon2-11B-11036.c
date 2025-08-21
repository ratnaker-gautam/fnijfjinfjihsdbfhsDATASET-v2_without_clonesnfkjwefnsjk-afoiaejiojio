//Falcon2-11B DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_MESSAGE_LENGTH 100

void handle_client(int client_socket);

int main() {
    struct sockaddr_in server_address;
    int server_fd, client_fd;

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        fprintf(stderr, "Failed to create socket\n");
        return 1;
    }

    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        fprintf(stderr, "Failed to bind socket\n");
        return 1;
    }

    if (listen(server_fd, 5) == -1) {
        fprintf(stderr, "Failed to listen on socket\n");
        return 1;
    }

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        fprintf(stderr, "Failed to accept client connection\n");
        return 1;
    }

    handle_client(client_fd);

    return 0;
}

void handle_client(int client_socket) {
    char message[MAX_MESSAGE_LENGTH];
    char response[MAX_MESSAGE_LENGTH];
    int message_length = 0;

    while (1) {
        memset(message, 0, MAX_MESSAGE_LENGTH);
        message_length = read(client_socket, message, MAX_MESSAGE_LENGTH);
        if (message_length == -1) {
            fprintf(stderr, "Error reading from client\n");
            break;
        }

        strncpy(response, "Received: ", 9);
        strncat(response, message, message_length);
        strncat(response, "\n", 1);

        write(client_socket, response, strlen(response));
    }

    close(client_socket);
}