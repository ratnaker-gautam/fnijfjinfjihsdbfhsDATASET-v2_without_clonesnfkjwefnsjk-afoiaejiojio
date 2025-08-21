//Code Llama-13B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Define server address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address and port
    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Socket binding failed");
        return -1;
    }

    // Listen to the socket for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Socket listening failed");
        return -1;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("Socket accepting failed");
        return -1;
    }

    // Read data from the client
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int bytes_read = recv(client_sock, buf, sizeof(buf), 0);
    if (bytes_read < 0) {
        perror("Socket read failed");
        return -1;
    }

    // Print the received data
    printf("Received data from client: %s\n", buf);

    // Write data to the client
    char *msg = "Hello, client!";
    int bytes_written = send(client_sock, msg, strlen(msg), 0);
    if (bytes_written < 0) {
        perror("Socket write failed");
        return -1;
    }

    // Close the client socket
    if (close(client_sock) < 0) {
        perror("Socket closing failed");
        return -1;
    }

    // Close the server socket
    if (close(sock) < 0) {
        perror("Socket closing failed");
        return -1;
    }

    return 0;
}