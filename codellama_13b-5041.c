//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Setup the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        printf("Error listening for incoming connections\n");
        return 1;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        printf("Error accepting incoming connection\n");
        return 1;
    }

    // Receive data from the client
    char buffer[1024];
    int n = recv(client_sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        printf("Error receiving data from client\n");
        return 1;
    }
    printf("Received %d bytes from client\n", n);

    // Send data back to the client
    char response[] = "Hello, client!";
    n = send(client_sock, response, sizeof(response), 0);
    if (n < 0) {
        printf("Error sending data to client\n");
        return 1;
    }
    printf("Sent %d bytes to client\n", n);

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}