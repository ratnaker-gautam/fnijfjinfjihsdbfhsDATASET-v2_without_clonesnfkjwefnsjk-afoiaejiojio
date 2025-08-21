//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <pthread.h>
#include <unistd.h>

// Max size for requests and responses
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 1024

// Proxy port
#define PROXY_PORT 8080

// Defines for GET and POST requests
#define GET_REQUEST "GET "
#define POST_REQUEST "POST "

// Forward declaration of client handling function
void *handle_client(void *arg);

int main() {
    // Create a listening socket
    int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to the proxy port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PROXY_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Start listening for connections
    if (listen(listen_socket, 10) == -1) {
        perror("listen");
        return 1;
    }

    // Main loop: accept connections and create threads to handle them
    while (1) {
        // Accept a connection
        int client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Create a thread to handle the client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *) client_socket) != 0) {
            perror("pthread_create");
            close(client_socket);
            continue;
        }

        // Detach the thread so it doesn't need to be joined
        pthread_detach(client_thread);
    }

    // Close the listening socket
    close(listen_socket);
    return 0;
}

// Function to handle a client connection
void *handle_client(void *arg) {
    // Get the client socket from the argument
    int client_socket = (int) arg;

    // Read the request from the client
    char request[MAX_REQUEST_SIZE];
    int request_len = read(client_socket, request, MAX_REQUEST_SIZE);
    if (request_len == -1) {
        perror("read");
        close(client_socket);
        return NULL;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, GET_REQUEST) != 0 && strcmp(method, POST_REQUEST) != 0) {
        // Invalid request
        write(client_socket, "HTTP/1.1 400 Bad Request\r\n\r\n", 28);
        close(client_socket);
        return NULL;
    }

    // Connect to the destination server
    struct hostent *host = gethostbyname(path);
    if (host == NULL) {
        // Invalid hostname
        write(client_socket, "HTTP/1.1 404 Not Found\r\n\r\n", 26);
        close(client_socket);
        return NULL;
    }

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        close(client_socket);
        return NULL;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr = *((struct in_addr *) host->h_addr);
    if (connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(client_socket);
        close(server_socket);
        return NULL;
    }

    // Forward the request to the destination server
    write(server_socket, request, request_len);

    // Read the response from the destination server
    char response[MAX_RESPONSE_SIZE];
    int response_len = read(server_socket, response, MAX_RESPONSE_SIZE);
    if (response_len == -1) {
        perror("read");
        close(client_socket);
        close(server_socket);
        return NULL;
    }

    // Forward the response to the client
    write(client_socket, response, response_len);

    // Close the client and server sockets
    close(client_socket);
    close(server_socket);

    return NULL;
}