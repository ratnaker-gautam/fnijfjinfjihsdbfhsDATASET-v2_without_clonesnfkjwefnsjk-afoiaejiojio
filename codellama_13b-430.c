//Code Llama-13B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char **argv) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set the socket options
    int optval = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(int));

    // Set the socket address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);

    // Read data from the client
    char buffer[256];
    int n = read(client_sock, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read() failed");
        exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Send data to the client
    char response[] = "Hello, client!";
    n = write(client_sock, response, sizeof(response));
    if (n < 0) {
        perror("write() failed");
        exit(1);
    }

    // Close the socket
    close(sock);
    close(client_sock);

    return 0;
}