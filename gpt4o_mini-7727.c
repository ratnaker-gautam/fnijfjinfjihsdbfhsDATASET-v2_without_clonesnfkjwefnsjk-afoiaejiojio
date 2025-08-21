//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080
#define HTML_RESPONSE "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<!DOCTYPE html><html><body><h1>Hello, World!</h1></body></html>"

void cryptic_log(const char *msg) {
    printf("[LOG]: %s\n", msg);
}

int create_server_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        cryptic_log("Socket creation failed.");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void bind_socket(int sockfd) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        cryptic_log("Binding failed.");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
}

void listen_for_connections(int sockfd) {
    if (listen(sockfd, 5) < 0) {
        cryptic_log("Listening failed.");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    cryptic_log("Listening for connections...");
}

void handle_request(int client_socket) {
    char buffer[BUF_SIZE];
    memset(buffer, 0, BUF_SIZE);
    read(client_socket, buffer, BUF_SIZE - 1);
    cryptic_log("Received request");
    printf("Request:\n%s\n", buffer);
    
    write(client_socket, HTML_RESPONSE, strlen(HTML_RESPONSE));
    cryptic_log("Response sent.");
    close(client_socket);
}

void serve_forever(int server_socket) {
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            cryptic_log("Failed to accept connection.");
            continue;
        }
        cryptic_log("Connection established.");
        handle_request(client_socket);
    }
}

int main() {
    cryptic_log("Initializing server...");
    int server_socket = create_server_socket();
    bind_socket(server_socket);
    listen_for_connections(server_socket);
    serve_forever(server_socket);
    
    close(server_socket);
    return 0;
}