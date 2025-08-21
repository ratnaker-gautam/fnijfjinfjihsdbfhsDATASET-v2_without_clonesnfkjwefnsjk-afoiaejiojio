//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_info {
    int sock;
    int port;
};

void start_server(struct server_info *server) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    server->sock = sock;
    server->port = PORT;

    // Set address and port number
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server->port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 5);

    printf("Server listening on port %d...\n", server->port);
}

void handle_client(struct server_info *server, int sock) {
    char buffer[256];

    // Accept the incoming connection
    int client_sock = accept(sock, NULL, NULL);

    // Read the client's message
    read(client_sock, buffer, 256);

    // Print the client's message
    printf("Client says: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close the client socket
    close(client_sock);
}

int main(int argc, char *argv[]) {
    struct server_info server;

    // Start the server
    start_server(&server);

    // Loop forever to handle incoming client connections
    while (1) {
        // Handle the client connection
        handle_client(&server, server.sock);
    }

    return 0;
}