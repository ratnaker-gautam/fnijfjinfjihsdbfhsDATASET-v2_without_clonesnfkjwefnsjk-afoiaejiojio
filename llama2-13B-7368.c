//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
typedef struct {
    int sock;    // Socket to client
    char name[50]; // Client name
} client_t;

// Function to handle client connections
void handle_client(int sock) {
    // Get client name
    char name[50];
    recv(sock, name, 50, 0);

    // Print client name and welcome message
    printf("Client %s has connected\n", name);

    // Accept client request
    char request[50];
    recv(sock, request, 50, 0);

    // Handle request
    if (strcmp(request, "GET /") == 0) {
        char *message = "Hello from server!";
        send(sock, message, strlen(message), 0);
    } else if (strcmp(request, "POST /") == 0) {
        char *message = "Hello from server!";
        send(sock, message, strlen(message), 0);
    } else {
        printf("Invalid request\n");
    }

    // Close client connection
    close(sock);
}

// Function to handle server loop
void serve_forever() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 5);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        handle_client(client_sock);
        close(client_sock);
    }

    close(sock);
}

int main() {
    serve_forever();
    return 0;
}