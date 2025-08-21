//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create the client socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    strcpy(buffer, "Hello, server!");
    send(sock_client, buffer, strlen(buffer), 0);

    // Receive the echoed message from the server
    recv(sock_client, buffer, 256, 0);
    printf("%s\n", buffer);

    // Close the client socket
    close(sock_client);

    // Create the server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind the server socket to a specific address and port
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    int client_sock = accept(sock_server, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Echo the message back to the client
    char buffer2[256];
    recv(client_sock, buffer2, 256, 0);
    printf("%s\n", buffer2);
    send(client_sock, buffer2, strlen(buffer2), 0);

    // Close the server socket
    close(sock_server);

    return 0;
}