//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void *handle_request(void *client_socket);
void send_response(int client_socket, const char *content_type, const char *body);
void serve_file(int client_socket, const char *file_path);
void handle_get_request(int client_socket, const char *url);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        
        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_request, (void *)(intptr_t)client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
        }
        pthread_detach(thread);
    }

    close(server_fd);
    return 0;
}

void *handle_request(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    read(sock, buffer, sizeof(buffer) - 1);
    buffer[BUFFER_SIZE - 1] = '\0';

    char method[16], url[256];
    sscanf(buffer, "%s %s", method, url);

    if (strcmp(method, "GET") == 0) {
        handle_get_request(sock, url);
    } else {
        send_response(sock, "text/plain", "Method not allowed\n");
    }

    close(sock);
    return NULL;
}

void handle_get_request(int client_socket, const char *url) {
    if (strcmp(url, "/") == 0) {
        const char *html_content = "<html><body><h1>Welcome to the simple web server!</h1></body></html>";
        send_response(client_socket, "text/html", html_content);
    } else if (strcmp(url, "/hello") == 0) {
        const char *html_content = "<html><body><h1>Hello, World!</h1></body></html>";
        send_response(client_socket, "text/html", html_content);
    } else if (strcmp(url, "/about") == 0) {
        const char *html_content = "<html><body><h1>About this server</h1><p>This is a simple web server implementation in C.</p></body></html>";
        send_response(client_socket, "text/html", html_content);
    } else {
        serve_file(client_socket, url);
    }
}

void serve_file(int client_socket, const char *file_path) {
    FILE *file = fopen(file_path + 1, "r");  // Skip the leading '/'
    if (!file) {
        send_response(client_socket, "text/plain", "404 Not Found\n");
        return;
    }

    char *content = NULL;
    size_t size = 0;
    fseek(file, 0, SEEK_END);
    size = ftell(file);
    rewind(file);

    content = malloc(size + 1);
    fread(content, 1, size, file);
    content[size] = '\0';

    fclose(file);
    send_response(client_socket, "text/plain", content);
    free(content);
}

void send_response(int client_socket, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s", content_type, strlen(body), body);
    send(client_socket, response, strlen(response), 0);
}