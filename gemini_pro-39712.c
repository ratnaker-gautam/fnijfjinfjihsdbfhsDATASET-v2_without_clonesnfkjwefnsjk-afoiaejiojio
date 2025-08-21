//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

// Function to handle client connections
void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char request[MAX_REQUEST_SIZE];
    char response[MAX_REQUEST_SIZE];
    int n;

    // Receive the request from the client
    n = recv(client_socket, request, MAX_REQUEST_SIZE, 0);
    if (n < 0) {
        perror("recv");
        close(client_socket);
        pthread_exit(NULL);
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *uri = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Validate the request
    if (strcmp(method, "GET") != 0) {
        snprintf(response, MAX_REQUEST_SIZE, "HTTP/1.1 405 Method Not Allowed\r\n\r\n");
        n = send(client_socket, response, strlen(response), 0);
        if (n < 0) {
            perror("send");
            close(client_socket);
            pthread_exit(NULL);
        }
        close(client_socket);
        pthread_exit(NULL);
    }

    // Connect to the remote server
    struct sockaddr_in server_addr;
    int server_socket;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, uri, &server_addr.sin_addr) != 1) {
        snprintf(response, MAX_REQUEST_SIZE, "HTTP/1.1 400 Bad Request\r\n\r\n");
        n = send(client_socket, response, strlen(response), 0);
        if (n < 0) {
            perror("send");
            close(client_socket);
            pthread_exit(NULL);
        }
        close(client_socket);
        pthread_exit(NULL);
    }
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        close(client_socket);
        pthread_exit(NULL);
    }
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(server_socket);
        close(client_socket);
        pthread_exit(NULL);
    }

    // Send the request to the remote server
    n = send(server_socket, request, strlen(request), 0);
    if (n < 0) {
        perror("send");
        close(server_socket);
        close(client_socket);
        pthread_exit(NULL);
    }

    // Receive the response from the remote server
    while ((n = recv(server_socket, response, MAX_REQUEST_SIZE, 0)) > 0) {
        // Send the response to the client
        n = send(client_socket, response, n, 0);
        if (n < 0) {
            perror("send");
            close(server_socket);
            close(client_socket);
            pthread_exit(NULL);
        }
    }

    // Close the sockets
    close(server_socket);
    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr;
    socklen_t client_addr_len;
    pthread_t client_threads[MAX_CLIENTS];
    int i = 0;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        return -1;
    }

    // Accept client connections
    while (1) {
        client_addr_len = sizeof(client_addr_len);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr_len, &client_addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client connection
        if (pthread_create(&client_threads[i++], NULL, handle_client, &client_socket) != 0) {
            perror("pthread_create");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}