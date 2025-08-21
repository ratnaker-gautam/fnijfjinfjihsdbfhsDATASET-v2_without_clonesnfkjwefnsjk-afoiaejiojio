//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void log_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void log_statistics(int client_socket, int total_connections, int total_requests) {
    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    
    char log_msg[BUFFER_SIZE];
    snprintf(log_msg, sizeof(log_msg), "Client %d connected at %sTotal Connections: %d, Total Requests: %d\n",
             client_socket, timestamp, total_connections, total_requests);

    FILE *log_file = fopen("server.log", "a");
    if (log_file == NULL) {
        log_error("Log file opening failed");
    }
    fprintf(log_file, "%s", log_msg);
    fclose(log_file);
}

int main() {
    int server_fd, client_socket, opt = 1;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        log_error("Socket creation failed");
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        log_error("setsockopt failed");
    }
    
    // Address structure setup
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        log_error("Binding failed");
    }
    
    // Start listening for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        log_error("Listening failed");
    }

    printf("Server listening on port %d\n", PORT);

    int total_connections = 0;
    int total_requests = 0;

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            log_error("Accept failed");
        }
        
        total_connections++;
        printf("Accepted new connection: %d\n", client_socket);
        
        // Log statistics
        log_statistics(client_socket, total_connections, total_requests);
        
        // Interaction loop with the client
        char buffer[BUFFER_SIZE] = {0};
        int bytes_read;
        while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
            total_requests++;
            printf("Received request from client %d: %s\n", client_socket, buffer);
            
            // Responding to the client
            char response[BUFFER_SIZE];
            snprintf(response, sizeof(response), "Request received: %s", buffer);
            send(client_socket, response, strlen(response), 0);
            
            // Clear buffer
            memset(buffer, 0, sizeof(buffer));
        }

        if (bytes_read == 0) {
            printf("Client %d disconnected\n", client_socket);
        } else if (bytes_read < 0) {
            log_error("Read failed");
        }

        // Close the client socket
        close(client_socket);
    }
    
    // Close the server socket
    close(server_fd);
    return 0;
}