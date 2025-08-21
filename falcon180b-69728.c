//Falcon-180B DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);

    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
        printf("Error accepting connection\n");
        exit(1);
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &server_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("Client connected: %s\n", client_ip);

    char message[MAX_MESSAGE_LENGTH];
    while (1) {
        memset(message, 0, sizeof(message));
        int bytes_received = recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);
        if (bytes_received <= 0) {
            printf("Error receiving message\n");
            break;
        }

        if (strcmp(message, "bye") == 0) {
            printf("Client disconnected: %s\n", client_ip);
            break;
        }

        time_t now = time(NULL);
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

        char response[MAX_MESSAGE_LENGTH];
        snprintf(response, sizeof(response), "Received message: %s at %s\n", message, timestamp);

        send(client_socket, response, strlen(response), 0);
    }

    close(client_socket);
    return 0;
}