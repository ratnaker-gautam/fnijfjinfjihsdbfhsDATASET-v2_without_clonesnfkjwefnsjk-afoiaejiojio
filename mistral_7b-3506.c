//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle client connection
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Send HTTP response header
    send(client_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"), 0);

    // Read request from client
    read_size = recv(client_socket, buffer, BUFFER_SIZE, 0);
    printf("Client request:\n%s", buffer);

    // Send welcome message to client
    send(client_socket, "<html><body><h1>Welcome to Simple Web Server!</h1></body></html>", strlen("<html><body><h1>Welcome to Simple Web Server!</h1></body></html>"), 0);

    // Close client connection
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Set up the address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the address
    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));

    // Listen for incoming connections
    listen(server_socket, 3);

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, NULL);

        // Handle the client request in a new thread
#ifdef _REENTRANT
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *(*)(void *))handle_client, (void *)client_socket);
        pthread_detach(thread_id);
#else
        handle_client(client_socket);
#endif
    }

    // Close the server socket
    close(server_socket);

    return 0;
}