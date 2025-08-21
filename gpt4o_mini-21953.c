//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_request(int client_sock) {
    char buffer[BUFFER_SIZE];
    int n = read(client_sock, buffer, BUFFER_SIZE - 1);
    
    if (n < 0) {
        perror("Error reading from socket");
        close(client_sock);
        return;
    }

    buffer[n] = '\0'; // Null-terminate the string
    printf("Request received:\n%s\n", buffer);

    // Prepare a simple HTTP response
    const char *response_header = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n";

    const char *response_body = 
        "<html><body>"
        "<h1>Welcome to My Simple Web Server!</h1>"
        "<p>This is a basic web server written in C.</p>"
        "</body></html>";

    // Send the response back to the client
    write(client_sock, response_header, strlen(response_header));
    write(client_sock, response_body, strlen(response_body));
    
    printf("Response sent!\n");
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any address
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket to the address and port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_sock, 5);
    printf("Server is running on port %d...\n", PORT);

    // Loop to accept and handle client requests
    while (1) {
        // Accept a new connection
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Error accepting connection");
            continue; // We can continue to accept new connections
        }

        printf("Client connected!\n");

        // Handle the client request
        handle_request(client_sock);
    }

    // Clean up (though in an infinite loop this won't be reached)
    close(server_sock);
    return 0;
}