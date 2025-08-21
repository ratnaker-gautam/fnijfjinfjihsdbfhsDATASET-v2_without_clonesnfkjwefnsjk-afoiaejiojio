//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFF_SIZE 4096

void handle_client(int client_socket);
void str_upper(char *str);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Assign IP, PORT
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified address and port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy Server is running on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("Client accept failed");
            continue;
        }

        printf("Client connected\n");
        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFF_SIZE];
    memset(buffer, 0, BUFF_SIZE);

    // Receive request from client
    int bytes_read = read(client_socket, buffer, BUFF_SIZE);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        return;
    }

    // Print the request
    printf("Request:\n%s\n", buffer);

    // Prepare response
    char *response_format = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    char modified_response[BUFF_SIZE];

    // Modify the request's path to uppercase (as a creative response)
    str_upper(buffer);

    // Combine response headers and modified content
    snprintf(modified_response, sizeof(modified_response), "%sModified Path: %s", response_format, buffer);

    // Send response to client
    write(client_socket, modified_response, strlen(modified_response));
    printf("Response sent to client\n");
}

void str_upper(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32;  // Convert to uppercase
        }
    }
}