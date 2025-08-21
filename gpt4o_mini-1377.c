//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTTP_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTML_CONTENT "<html><head><title>Simple Web Server</title></head><body><h1>Welcome to the Simple Web Server!</h1></body></html>"
#define HTTP_NOT_FOUND "HTTP/1.1 404 NOT FOUND\r\nContent-Type: text/html\r\n\r\n"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    int num_bytes = read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (num_bytes < 0) {
        perror("Error reading from socket");
        close(client_socket);
        return;
    }
    
    buffer[num_bytes] = '\0'; // Null-terminate the buffer
    printf("Received request:\n%s\n", buffer);
    
    // Parsing the request
    if (strncmp(buffer, "GET / ", 6) == 0 || strncmp(buffer, "GET /index.html", 16) == 0) {
        // Serve the HTML content
        write(client_socket, HTTP_OK, strlen(HTTP_OK));
        write(client_socket, HTML_CONTENT, strlen(HTML_CONTENT));
    } else {
        // Handle 404 Not Found
        write(client_socket, HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
    }
    
    close(client_socket); // Close the socket
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Creating socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }
    
    // Setting up the address structure
    memset((char *)&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Binding socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }
    
    // Listening for incoming connections
    listen(server_socket, 5);
    printf("Server is running on port %d...\n", PORT);
    
    while (1) {
        // Accepting a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error on accept");
        }
        
        // Handling the client request
        handle_client_request(client_socket);
    }
    
    close(server_socket); // Close the server socket
    return 0;
}