//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct client {
    int socket;
    struct sockaddr_in addr;
    char name[256];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void handle_client(int socket) {
    char buffer[256];
    int n;

    while ((n = read(socket, buffer, sizeof(buffer))) > 0) {
        buffer[n] = '\0';
        printf("Received message from client: %s\n", buffer);

        // Echo the message back to the client
        write(socket, buffer, strlen(buffer));
    }

    if (n == 0) {
        printf("Client disconnected\n");
        close(socket);
        num_clients--;
    } else {
        perror("Error reading from client");
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    int i;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        return 1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding server socket to address");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Error listening for incoming connections");
        return 1;
    }

    // Accept incoming connections and handle them in a separate thread
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Add the client to the list of clients
        clients[num_clients].socket = client_socket;
        clients[num_clients].addr = client_addr;
        num_clients++;

        // Create a new thread to handle the client
        pthread_t thread;
        pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}