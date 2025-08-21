//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to all available network interfaces
    bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    printf("Server started. Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        int client_sock = accept(sock, NULL, NULL);

        // Print the client's IP address and port number
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr*) &client_addr, &client_len);
        printf("Connection from %s on port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from the client
        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);

        // Print the received data
        printf("Received data: %s\n", buffer);

        // Send a response back to the client
        char *response = "Hello, client!";
        send(client_sock, response, strlen(response), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}