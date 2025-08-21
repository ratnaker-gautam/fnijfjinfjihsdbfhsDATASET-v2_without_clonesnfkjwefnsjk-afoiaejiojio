//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

int main() {
    int sock_fd, new_sock_fd, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUFFER_SIZE];

    // Create a socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Set the server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address and port
    bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock_fd, MAX_CONNECTIONS);

    while (1) {
        // Accept an incoming connection
        new_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);

        // Read data from the client
        bytes_received = recv(new_sock_fd, buffer, MAX_BUFFER_SIZE, 0);

        // Print the data received from the client
        printf("Received data from client: %s\n", buffer);

        // Send data back to the client
        send(new_sock_fd, "Thank you for connecting!", strlen("Thank you for connecting!"), 0);

        // Close the connection
        close(new_sock_fd);
    }

    // Close the socket
    close(sock_fd);

    return 0;
}