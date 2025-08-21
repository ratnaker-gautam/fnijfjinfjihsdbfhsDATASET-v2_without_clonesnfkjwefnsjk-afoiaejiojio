//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024
#define PORT_RANGE 1024

struct server_info {
    int port;
    char ip[INET_ADDRSTRLEN];
};

struct client_info {
    int sock;
    struct server_info server;
};

void handle_client(int sock) {
    char buffer[1024];
    struct server_info server;

    // Get server information
    getsockname(sock, (struct sockaddr *)&server, &server.port);
    inet_ntop(AF_INET, &server.ip, buffer, sizeof(buffer));

    // Print server information
    printf("Server: %s (%d)\n", buffer, server.port);

    // Close connection
    close(sock);
}

int main() {
    int sock, client_sock;
    struct server_info server;
    struct client_info client;

    // Create server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Bind server socket
    server.port = 8080;
    inet_pton(AF_INET, "127.0.0.1", &server.ip);
    bind(sock, (struct sockaddr *)&server, sizeof(server));

    // Listen for clients
    listen(sock, 3);

    // Accept client connection
    client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Store client information
    client.sock = client_sock;
    getsockname(client_sock, (struct sockaddr *)&client.server, &client.server.port);

    // Handle client connection
    handle_client(client_sock);

    // Close client connection
    close(client_sock);

    // Close server socket
    close(sock);

    return 0;
}