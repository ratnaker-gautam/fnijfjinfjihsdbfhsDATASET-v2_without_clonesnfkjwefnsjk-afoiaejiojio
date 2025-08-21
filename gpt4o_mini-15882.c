//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void *handle_client(void *client_socket);
void send_response(int sock, const char *status, const char *content_type, const char *body);
void handle_request(char *request, int sock);

int main() {
    int server_sock, client_sock, opt = 1;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, BACKLOG) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        if ((client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Accepted a connection...\n");

        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_client, (void *)(intptr_t)client_sock) != 0) {
            perror("Failed to create thread");
            close(client_sock);
        } else {
            pthread_detach(thread);
        }
    }

    close(server_sock);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUF_SIZE];
    int bytes_read;

    bytes_read = read(sock, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';

    printf("Received request:\n%s\n", buffer);
    handle_request(buffer, sock);
    close(sock);
    return NULL;
}

void handle_request(char *request, int sock) {
    char *method = strtok(request, " ");
    char *uri = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    if (strcmp(method, "GET") == 0) {
        if (strcmp(uri, "/") == 0) {
            const char *body = "<html><body><h1>Welcome to Simple Web Server!</h1></body></html>";
            send_response(sock, "HTTP/1.1 200 OK", "text/html", body);
        } else {
            const char *body = "<html><body><h1>404 Not Found</h1></body></html>";
            send_response(sock, "HTTP/1.1 404 Not Found", "text/html", body);
        }
    } else {
        const char *body = "<html><body><h1>405 Method Not Allowed</h1></body></html>";
        send_response(sock, "HTTP/1.1 405 Method Not Allowed", "text/html", body);
    }
}

void send_response(int sock, const char *status, const char *content_type, const char *body) {
    char response[BUF_SIZE];
    int body_length = strlen(body);

    sprintf(response, "%s\r\nContent-Type: %s\r\nContent-Length: %d\r\n\r\n%s", 
            status, content_type, body_length, body);

    write(sock, response, strlen(response));
}