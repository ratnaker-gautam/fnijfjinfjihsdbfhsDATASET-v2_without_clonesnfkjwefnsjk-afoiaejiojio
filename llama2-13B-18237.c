//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024

struct client_info {
    char client_ip[MAX_CLIENT_LEN];
    unsigned short client_port;
};

struct server_info {
    char server_ip[MAX_SERVER_LEN];
    unsigned short server_port;
};

int main(void) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(struct client_info);
    socklen_t server_len = sizeof(struct server_info);
    char buffer[2048];

    // Create a socket for the client
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client == -1) {
        perror("Error creating client socket");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Create a socket for the server
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the server socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept an incoming connection
    client_len = sizeof(struct client_info);
    client_addr = server_addr;
    if (accept(sock_server, (struct sockaddr *)&client_addr, &client_len) < 0) {
        perror("Error accepting incoming connection");
        exit(1);
    }

    // Read data from the client
    read(sock_client, buffer, 2048);

    // Print the client IP and port
    printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr));
    printf("Client Port: %hu\n", ntohs(client_addr.sin_port));

    // Send a response back to the client
    char *response = "Hello, client!";
    send(sock_client, response, strlen(response), 0);

    // Close the client and server sockets
    close(sock_client);
    close(sock_server);

    return 0;
}