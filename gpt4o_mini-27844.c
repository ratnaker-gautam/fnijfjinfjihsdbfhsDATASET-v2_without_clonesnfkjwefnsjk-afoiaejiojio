//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void parse_request(char *request, char *method, char *url);
void forward_request(int server_socket, char *request);
void send_response(int client_socket, char *response, int response_length);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_length = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is listening on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_length);
        if (client_socket < 0) {
            perror("Client accept failed");
            continue;  // Move on to the next connection
        }
        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char request[BUFFER_SIZE];
    int request_length = read(client_socket, request, sizeof(request) - 1);
    if (request_length < 0) {
        perror("Failed to read request from client");
        return;
    }
    request[request_length] = '\0';

    char method[10], url[256];
    parse_request(request, method, url);

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create server socket");
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // Default to HTTP port

    if (inet_pton(AF_INET, url, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(server_socket);
        return;
    }

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(server_socket);
        return;
    }

    forward_request(server_socket, request);
    char response[BUFFER_SIZE];
    int response_length = read(server_socket, response, sizeof(response) - 1);
    if (response_length < 0) {
        perror("Failed to read response from server");
    } else {
        response[response_length] = '\0';
        send_response(client_socket, response, response_length);
    }

    close(server_socket);
}

void parse_request(char *request, char *method, char *url) {
    sscanf(request, "%s %s", method, url);
    // Only for example purpose, assumes URL is in the form 'http://example.com/path'
    char *url_start = strstr(url, "://");
    if (url_start) {
        url_start += 3; // Skip the '://'
        char *path_start = strchr(url_start, '/');
        if (path_start) {
            *path_start = '\0'; // Separate host from path
        }
    }
}

void forward_request(int server_socket, char *request) {
    write(server_socket, request, strlen(request));
}

void send_response(int client_socket, char *response, int response_length) {
    write(client_socket, response, response_length);
}