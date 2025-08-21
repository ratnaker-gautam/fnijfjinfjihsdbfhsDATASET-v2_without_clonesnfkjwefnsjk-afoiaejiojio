//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 %d %s\r\nContent-Type: text/html\r\nContent-Length: %zu\r\n\r\n%s"

typedef struct {
    int client_socket;
    struct sockaddr_in client_addr;
} client_t;

const char *html_content = "<html><body><h1>Welcome to the Simple Web Server!</h1></body></html>";

void *handle_client(void *arg) {
    client_t *client = (client_t *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Read HTTP request from the client
    bytes_received = read(client->client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        perror("Failed to read from socket");
        close(client->client_socket);
        free(client);
        return NULL;
    }
    
    buffer[bytes_received] = '\0'; // Null-terminate the buffer

    // Print the request to the console
    printf("Received request:\n%s\n", buffer);

    // Send HTTP response
    const char *status_line = "200 OK";
    size_t content_length = strlen(html_content);
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), RESPONSE_TEMPLATE, 200, status_line, content_length, html_content);

    write(client->client_socket, response, strlen(response));

    // Clean up
    close(client->client_socket);
    free(client);
    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("ERROR: Could not create socket");
        return EXIT_FAILURE;
    }

    // Initialize socket structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any interface
    server_addr.sin_port = htons(PORT); // Convert port number to network byte order

    // Bind the host address using bind()
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR: Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Start listening for clients
    if (listen(server_socket, 5) < 0) {
        perror("ERROR: Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Simple Web Server is running on port %d...\n", PORT);

    while(1) {
        client_t *client = malloc(sizeof(client_t));
        if (!client) {
            perror("Failed to allocate memory for client");
            continue;
        }

        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("ERROR: Accept failed");
            free(client);
            continue;
        }

        // Store the client socket and address
        client->client_socket = client_socket;
        client->client_addr = client_addr;

        // Create a new thread for the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, client) != 0) {
            perror("ERROR: Could not create thread");
            close(client_socket);
            free(client);
            continue;
        }

        // Detach the thread
        pthread_detach(thread_id);
    }

    // Close the server socket (this code will never be reached in this loop)
    close(server_socket);
    return EXIT_SUCCESS;
}