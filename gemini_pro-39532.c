//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a listening socket
    int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("Error creating listening socket");
        return EXIT_FAILURE;
    }

    // Bind the listening socket to an address and port
    struct sockaddr_in listen_addr;
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(8080);
    int bind_result = bind(listen_socket, (struct sockaddr *) &listen_addr, sizeof(listen_addr));
    if (bind_result == -1) {
        perror("Error binding listening socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(listen_socket, 5) == -1) {
        perror("Error listening for incoming connections");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        int client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Read the request from the client
        char buffer[MAX_BUFFER_SIZE];
        int num_bytes_read = read(client_socket, buffer, MAX_BUFFER_SIZE - 1);
        if (num_bytes_read == -1) {
            perror("Error reading request from client");
            close(client_socket);
            continue;
        }

        // Parse the request
        char *method = strtok(buffer, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Send the request to the server
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == -1) {
            perror("Error creating server socket");
            close(client_socket);
            continue;
        }

        struct hostent *server_hostent = gethostbyname("www.example.com");
        if (server_hostent == NULL) {
            perror("Error resolving server hostname");
            close(client_socket);
            continue;
        }

        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = ((struct in_addr *) server_hostent->h_addr)->s_addr;
        server_addr.sin_port = htons(80);
        int connect_result = connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
        if (connect_result == -1) {
            perror("Error connecting to server");
            close(client_socket);
            continue;
        }

        // Send the request to the server
        write(server_socket, buffer, num_bytes_read);

        // Read the response from the server
        char server_response[MAX_BUFFER_SIZE];
        int num_bytes_received = read(server_socket, server_response, MAX_BUFFER_SIZE - 1);
        if (num_bytes_received == -1) {
            perror("Error reading response from server");
            close(client_socket);
            continue;
        }

        // Send the response to the client
        write(client_socket, server_response, num_bytes_received);

        // Close the client socket
        close(client_socket);

        // Close the server socket
        close(server_socket);
    }

    // Close the listening socket
    close(listen_socket);

    return EXIT_SUCCESS;
}