//GEMINI-pro DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

// Define the data structure for the client information
typedef struct client_info {
    int socket_fd;
    struct sockaddr_in address;
} client_info;

// Define the function to handle client connections
void handle_client(client_info* client) {
    char buffer[1024];
    int n;

    // Read the client's request
    n = read(client->socket_fd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error reading from client");
        close(client->socket_fd);
        return;
    }

    // Parse the client's request
    char* request = strtok(buffer, " ");
    if (strcmp(request, "GET") != 0) {
        // If the request is not a GET request, send a 400 Bad Request response
        char* response = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
        write(client->socket_fd, response, strlen(response));
        close(client->socket_fd);
        return;
    }

    char* path = strtok(NULL, " ");
    if (strcmp(path, "/") == 0) {
        path = "/index.html";
    }

    // Read the file from the file system
    FILE* file = fopen(path, "r");
    if (file == NULL) {
        // If the file cannot be opened, send a 404 Not Found response
        char* response = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
        write(client->socket_fd, response, strlen(response));
        close(client->socket_fd);
        return;
    }

    // Get the size of the file
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Send the file to the client
    char* response = malloc(sizeof(char) * (file_size + 1024));
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %ld\r\n\r\n", file_size);
    write(client->socket_fd, response, strlen(response));
    while ((n = fread(response, 1, file_size, file)) > 0) {
        write(client->socket_fd, response, n);
    }
    free(response);
    fclose(file);

    // Close the client's socket
    close(client->socket_fd);
}

int main() {
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("Error setting socket options");
        return 1;
    }

    // Bind the socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket to port");
        return 1;
    }

    // Listen for client connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Error listening for client connections");
        return 1;
    }

    // Accept client connections
    while (1) {
        client_info client;
        socklen_t client_len = sizeof(client.address);
        client.socket_fd = accept(server_fd, (struct sockaddr*)&client.address, &client_len);
        if (client.socket_fd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection
        handle_client(&client);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}