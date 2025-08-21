//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void *handle_client(void *client_socket);
void respond(int client_socket, const char *status_line, const char *content_type, const char *body);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("Failed to listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket) != 0) {
            perror("Failed to create thread");
            close(client_socket);
        } else {
            pthread_detach(thread_id); // Automatically reclaim resources when thread terminates
        }
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
  
    memset(buffer, 0, BUFFER_SIZE);
    read(sock, buffer, BUFFER_SIZE - 1);
  
    printf("Received request:\n%s\n", buffer);
  
    if (strstr(buffer, "GET / ") != NULL) { // Basic route handling
        const char *response_body = "<html><body><h1>Welcome to the Simple Web Server!</h1></body></html>";
        respond(sock, "HTTP/1.1 200 OK", "text/html", response_body);
    } else if (strstr(buffer, "GET /about ") != NULL) {
        const char *response_body = "<html><body><h1>About Us</h1><p>This is a simple web server example.</p></body></html>";
        respond(sock, "HTTP/1.1 200 OK", "text/html", response_body);
    } else {
        respond(sock, "HTTP/1.1 404 Not Found", "text/html", "<html><body><h1>404 Not Found</h1></body></html>");
    }

    close(sock);
    return NULL;
}

void respond(int client_socket, const char *status_line, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    int content_length = strlen(body);

    snprintf(response, sizeof(response),
             "%s\nContent-Type: %s\nContent-Length: %d\n\n%s",
             status_line, content_type, content_length, body);

    write(client_socket, response, strlen(response));
}