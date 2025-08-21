//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Clear the buffer
    memset(buffer, 0, sizeof(buffer));
    
    // Read the HTTP request
    read(client_socket, buffer, sizeof(buffer) - 1);

    // Log the request (just for fun)
    printf("Received request:\n%s\n", buffer);

    // Prepare the HTTP response
    const char *http_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    const char *html_content = "<html><head><title>Grateful Server</title></head>"
                               "<body><h1>Welcome to the Grateful Web Server!</h1>"
                               "<p>Thank you for visiting!</p></body></html>";

    // Send the HTTP response back to the client
    send(client_socket, http_header, strlen(http_header), 0);
    send(client_socket, html_content, strlen(html_content), 0);

    // Close the connection
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Server socket created successfully.\n");

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Binding socket on port %d.\n", PORT);

    // Start listening for connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Respond to the client
        respond(client_socket);
        printf("Response sent to client. Connection closed.\n");
    }

    // Close the server socket (unreachable code due to infinite loop)
    close(server_socket);
    printf("Server shut down.\n");
    return 0;
}