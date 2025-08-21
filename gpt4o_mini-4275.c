//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024
#define HTML_RESPONSE_SIZE 2048

const char* HTML_TEMPLATE = 
    "<html>\n"
    "<head><title>Simple Web Server</title></head>\n"
    "<body>\n"
    "<h1>Welcome to My Simple Web Server!</h1>\n"
    "<p>This is a basic HTTP server written in C.</p>\n"
    "<p>Enjoy the power of C programming!</p>\n"
    "</body>\n"
    "</html>\n";

void respond_with_html(int client_socket) {
    char response[HTML_RESPONSE_SIZE];

    // Create an HTTP response
    sprintf(response,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n"
            "\r\n"
            "%s",
            strlen(HTML_TEMPLATE), HTML_TEMPLATE);

    // Send the response to the client
    write(client_socket, response, strlen(response));
    close(client_socket);
    printf("Response sent to client!\n");
}

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Read the request from the client
    read(client_socket, buffer, sizeof(buffer) - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // null terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Check if the request is valid (this is a simple check)
    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
        respond_with_html(client_socket);
    } else {
        // Handle unsupported request
        const char* response = "HTTP/1.1 404 Not Found\r\n"
                               "Content-Length: 0\r\n"
                               "Connection: close\r\n"
                               "\r\n";
        write(client_socket, response, strlen(response));
        close(client_socket);
        printf("404 response sent to client!\n");
    }
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Step 1: Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Failed to create socket");
        return 1;
    }
    printf("Socket created successfully! 🎉\n");

    // Step 2: Prepare the sockaddr_in structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Using the defined port!

    // Step 3: Bind the socket to the address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }
    printf("Bind successful to port %d! 🔒\n", PORT);

    // Step 4: Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }
    printf("Server is now listening for connections... 🚀\n");

    // Step 5: Accept and handle connections
    while (1) {
        printf("Waiting for a client to connect... ⏳\n");
        client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Go back to waiting for the next connection
        }
        printf("Connection accepted! 🎉\n");

        // Handle the request
        handle_request(client_socket);
    }

    // Close the server socket (unreachable in this code)
    close(server_fd);
    return 0;
}