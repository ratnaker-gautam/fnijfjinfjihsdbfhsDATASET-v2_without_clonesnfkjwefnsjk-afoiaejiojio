//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Simple HTTP server port
#define PORT 8080
#define HTML_CONTENT_TYPE "text/html"

// HTML with JavaScript to be served
const char *html_page = 
"<!DOCTYPE html>\n"
"<html lang=\"en\">\n"
"<head>\n"
"    <meta charset=\"UTF-8\">\n"
"    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
"    <title>Hello World Plugin</title>\n"
"    <script type=\"text/javascript\">\n"
"        function showAlert() {\n"
"            alert('Hello from your C Browser Plugin!');\n"
"        }\n"
"    </script>\n"
"</head>\n"
"<body>\n"
"    <h1>Hello World Browser Plugin</h1>\n"
"    <button onclick=\"showAlert()\">Click Me!</button>\n"
"</body>\n"
"</html>\n";

void handle_client(int client_socket) {
    char buffer[1024];
    int read_size;

    // Read the request
    read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("Read error");
        close(client_socket);
        return;
    }
    buffer[read_size] = '\0';
    
    // Prepare HTTP response
    char response[2048];
    snprintf(response, sizeof(response), 
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "\r\n"
             "%s",
             HTML_CONTENT_TYPE, strlen(html_page), html_page);

    // Send response
    write(client_socket, response, strlen(response));
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accepting client connections
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client
        handle_client(client_socket);
    }

    // Cleanup (never reached in this example)
    close(server_fd);
    return 0;
}