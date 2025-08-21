//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUF_SIZE 1024

void respond(int client_socket, const char *message) {
    char response[BUF_SIZE];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n%s", message);
    write(client_socket, response, strlen(response));
}

void handle_client(int client_socket) {
    char buffer[BUF_SIZE];
    int read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("Read failed");
        close(client_socket);
        return;
    }
    
    buffer[read_size] = '\0'; // NULL-terminate the buffer

    if (strstr(buffer, "GET /hello") != NULL) {
        respond(client_socket, "<h1>Hello, World!</h1>");
    } else if (strstr(buffer, "GET /goodbye") != NULL) {
        respond(client_socket, "<h1>Goodbye, Friend!</h1>");
    } else {
        respond(client_socket, "<h1>404 Not Found</h1>");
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

    printf("Server running on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}