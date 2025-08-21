//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void chat_with_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char *welcome_message = "Welcome to the Silly Chat Server!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("A client has left the chat room silently.\n");
            break;
        }

        printf("Client says: %s", buffer);
        
        if (strstr(buffer, "how are you") != NULL) {
            send(client_socket, "I'm just a bunch of 1s and 0s, doing great!\n", 45, 0);
        } else if (strstr(buffer, "knock knock") != NULL) {
            send(client_socket, "Who's there? \n", 15, 0);
        } else if (strstr(buffer, "cat") != NULL) {
            send(client_socket, "Did someone say cat? I'm feline good!\n", 38, 0);
        } else if (strstr(buffer, "bye") != NULL) {
            send(client_socket, "Goodbye! Come back for more laughs!\n", 36, 0);
            break;
        } else {
            send(client_socket, "I don't understand that! But your humor is impressive!\n", 54, 0);
        }
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Oops! Socket creation failed.");
        return EXIT_FAILURE;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Oops! Binding failed. Someone must have tied a knot on it.");
        close(server_socket);
        return EXIT_FAILURE;
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed. Can someone stop whispering?");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Silly Chat Server is running on port %d! Come join the fun!\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Something went wrong while accepting a client. Are they playing hide and seek?");
            continue;
        }

        printf("A silly guest has joined the chat!\n");
        chat_with_client(client_socket);
    }

    close(server_socket);
    return 0;
}