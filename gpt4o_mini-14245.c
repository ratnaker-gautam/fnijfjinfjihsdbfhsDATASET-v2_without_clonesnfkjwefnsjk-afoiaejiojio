//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));

    // Read the client's request
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    // Prepare a simple HTML response
    const char *response_header = "HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/html\r\n"
                                  "Connection: close\r\n\r\n";
    const char *html_content = "<html><body>"
                               "<h1>Welcome to My Simple Web Server!</h1>"
                               "<p>This is a basic example of a web server in C.</p>"
                               "<p>Enjoy your stay!</p>"
                               "</body></html>";

    // Send header and then the content
    write(client_socket, response_header, strlen(response_header));
    write(client_socket, html_content, strlen(html_content));

    // Close the socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Configure the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listening failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    // Main server loop
    while (1) {
        // Wait for a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Connection failed");
            continue; // Handle error and continue listening
        }

        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (unreachable code in this case)
    close(server_socket);
    return EXIT_SUCCESS;
}