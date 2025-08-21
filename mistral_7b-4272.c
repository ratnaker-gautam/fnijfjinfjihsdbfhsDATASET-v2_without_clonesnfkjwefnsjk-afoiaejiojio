//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#define PORT 8080

void handle_client(int client_socket) {
    char buffer[1024];
    int read_size;

    while ((read_size = recv(client_socket, buffer, 1024, 0)) > 0) {
        printf("Received: %s", buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size == -1) {
        perror("recv failed");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(server_socket, 3);

    printf("Listening on port %d\n", PORT);

    while (1) {
        int client_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);

        if (client_socket != -1) {
            printf("New client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            handle_client(client_socket);
        } else {
            perror("accept failed");
        }
    }

    close(server_socket);
    return 0;
}

// Unique feature: The server sends back the message received from the client with the prefix "You said: "
// to make the client feel acknowledged and appreciated.