//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_USERNAME_LENGTH 50
#define MAX_MESSAGE_LENGTH 100
#define DELIMITER " "

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Server started on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        char username[MAX_USERNAME_LENGTH];
        send(client_socket, "Enter your username: ", strlen("Enter your username: "), 0);
        recv(client_socket, username, MAX_USERNAME_LENGTH, 0);
        send(client_socket, "Welcome, ", strlen("Welcome, "), 0);
        send(client_socket, username, strlen(username), 0);
        send(client_socket, " has joined the chat.\n", strlen(" has joined the chat.\n"), 0);

        char message[MAX_MESSAGE_LENGTH];
        while (1) {
            memset(message, 0, sizeof(message));
            recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);
            send(client_socket, message, strlen(message), 0);

            if (strcmp(message, "/quit") == 0) {
                break;
            }
        }

        close(client_socket);
        printf("Client disconnected\n");
    }

    close(server_socket);
    return 0;
}