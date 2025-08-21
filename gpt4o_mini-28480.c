//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTML_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"
#define HTML_PAGE "<html><head><title>Simple Web Server</title></head><body><h1>Hello, Ada Lovelace!</h1><p>Welcome to the Simple Web Server.</p></body></html>"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Read the client's request
    read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        close(client_socket);
        error("Error reading from socket");
    }
    
    // Null-terminate the buffer
    buffer[read_size] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Prepare the response
    char *response = (char *)malloc(strlen(HTML_HEADER) + strlen(HTML_PAGE) + 1);
    if (response == NULL) {
        close(client_socket);
        error("Memory allocation failed for response");
    }
    
    // Construct the complete HTTP response
    strcpy(response, HTML_HEADER);
    strcat(response, HTML_PAGE);

    // Send the response to the client
    write(client_socket, response, strlen(response));

    // Clean up
    free(response);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error creating socket");
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }
    
    // Start listening for connections
    listen(server_socket, 5);
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            error("Error accepting connection");
        }
        
        // Handle the client
        handle_client(client_socket);
    }

    // Close the server socket (this will never be reached in this example)
    close(server_socket);
    return 0;
}