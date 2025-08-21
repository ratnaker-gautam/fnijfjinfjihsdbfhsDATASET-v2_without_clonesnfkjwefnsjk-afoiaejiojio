//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUF_SIZE 2048

void *handle_client(void *client_socket);
void send_response(int client_socket, const char *header, const char *body);

// Start of the web server
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create the server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Make the socket listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    // Main server loop
    while (1) {
        // Accept incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Client accept failed");
            continue;
        }

        // Handle the client in a new thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket);
        pthread_detach(thread_id); // Detach thread to reclaim resources automatically
    }

    // Close the server socket (this line will never be reached)
    close(server_socket);
    return 0;
}

// Function to handle client requests
void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUF_SIZE];

    // Read client's request
    read(sock, buffer, BUF_SIZE);
    printf("Received request:\n%s\n", buffer);

    // Basic response for all HTTP requests
    const char *response_body = "<html><body><h1>Hello from Simple Web Server!</h1></body></html>";
    const char *response_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\nContent-Length: ";
    
    // Prepare the complete response header with content length
    char response[BUF_SIZE];
    int content_length = strlen(response_body);
    
    // Form the complete HTTP response
    sprintf(response, "%s%d\r\n\r\n%s", response_header, content_length, response_body);

    // Send response to the client
    send_response(sock, response_header, response_body);

    // Close the client socket
    close(sock);
    return NULL;
}

// Function to send the response to client
void send_response(int client_socket, const char *header, const char *body) {
    char response[BUF_SIZE];
    int content_length = strlen(body);
    
    sprintf(response, "%s%d\r\n\r\n%s", header, content_length, body);
    write(client_socket, response, strlen(response));
}