//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define ALLOWED_IP "192.168.1.100"

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int status;

    // Set up the server socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    status = accept(sock, (struct sockaddr *)&client_addr, &client_len);

    // Check if the client IP address is allowed
    if (inet_pton(AF_INET, ALLOWED_IP, &client_addr.sin_addr) <= 0) {
        close(sock);
        return 0;
    }

    // Allow the incoming connection
    printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));

    // Handle the incoming connection
    char buffer[1024];
    read(sock, buffer, 1024);
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);

    return 0;
}