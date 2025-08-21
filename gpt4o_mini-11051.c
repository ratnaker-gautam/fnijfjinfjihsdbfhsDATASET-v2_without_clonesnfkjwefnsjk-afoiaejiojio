//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function Prototypes
int create_server_socket();
void handle_client(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void log_request(const char *request);

int main() {
    int server_socket = create_server_socket();
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_socket;

    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_len);
        if (client_socket < 0) {
            perror("Error on accept");
            continue;
        }

        // Handle client requests in a separate function
        handle_client(client_socket);
        
        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}

// Function to create a server socket and bind it to the specified port
int create_server_socket() {
    int sockfd;
    struct sockaddr_in server_address;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(sockfd, 5);
    return sockfd;
}

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read request from client
    read(client_socket, buffer, BUFFER_SIZE - 1);
    log_request(buffer);

    // Respond with a simple HTML page
    send_response(client_socket, "HTTP/1.1 200 OK", "text/html", "<html><body><h1>Welcome to the Simple Web Server!</h1></body></html>");
}

// Function to send an HTTP response to the client
void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];

    // Create the HTTP response
    sprintf(response, "%s\nContent-Type: %s\nContent-Length: %zu\n\n%s", status, content_type, strlen(body), body);
    write(client_socket, response, strlen(response));
}

// Function to log the requests received
void log_request(const char *request) {
    printf("Received Request:\n%s\n", request);
}