//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTML_HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define NOT_FOUND_HEADER "HTTP/1.1 404 NOT FOUND\r\nContent-Type: text/html\r\n\r\n"

void serve_file(int client_socket, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        const char *not_found_response = NOT_FOUND_HEADER "<h1>404 Not Found</h1>";
        send(client_socket, not_found_response, strlen(not_found_response), 0);
        return;
    }

    char response[BUFFER_SIZE];
    size_t bytes_read;
    send(client_socket, HTML_HEADER, strlen(HTML_HEADER), 0);
    while ((bytes_read = fread(response, 1, sizeof(response), file)) > 0) {
        send(client_socket, response, bytes_read, 0);
    }

    fclose(file);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (strncmp(buffer, "GET / ", 6) == 0) {
        serve_file(client_socket, "index.html");
    } else if (strncmp(buffer, "GET /about ", 11) == 0) {
        serve_file(client_socket, "about.html");
    } else {
        const char *not_found_response = NOT_FOUND_HEADER "<h1>404 Not Found</h1>";
        send(client_socket, not_found_response, strlen(not_found_response), 0);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}