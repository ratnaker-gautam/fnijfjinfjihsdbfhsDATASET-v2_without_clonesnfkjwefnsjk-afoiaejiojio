//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

#define BUFFER_SIZE 8192
#define DEFAULT_PORT 8080

void handle_client(int client_sock);
void relay_request(int client_sock, const char *host, int port);
void log_error(const char *msg);
void log_info(const char *msg);

int main(int argc, char *argv[]) {
    int port = DEFAULT_PORT;
    if (argc > 1) {
        port = atoi(argv[1]);
    }

    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        log_error("Failed to create socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        log_error("Binding failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    if (listen(server_sock, 5) < 0) {
        log_error("Listen failed");
        close(server_sock);
        return EXIT_FAILURE;
    }

    log_info("Proxy server is listening on port...");

    while (1) {
        int client_sock = accept(server_sock, NULL, NULL);
        if (client_sock < 0) {
            log_error("Accepting failed");
            continue;
        }
        handle_client(client_sock);
        close(client_sock);
    }

    close(server_sock);
    return EXIT_SUCCESS;
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    ssize_t received_size = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
    if (received_size < 0) {
        log_error("Receiving failed");
        return;
    }
    
    buffer[received_size] = '\0';

    char method[10], host[100], path[200];
    int port = 80;

    // Paranoidly parsing the request line
    if (sscanf(buffer, "%s %s %*s", method, path) < 2) {
        log_error("Invalid request");
        return;
    }

    if (strncmp(method, "GET", 3) != 0) {
        log_error("Only GET requests are supported.");
        return;
    }

    // Extract host and port from request header
    char *host_position = strstr(buffer, "Host: ");
    if (host_position) {
        sscanf(host_position, "Host: %s", host);
        char *colon = strchr(host, ':');
        if (colon) {
            *colon = '\0';
            port = atoi(colon + 1);
        }
    } else {
        log_error("Host header missing");
        return;
    }

    relay_request(client_sock, host, port);
}

void relay_request(int client_sock, const char *host, int port) {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        log_error("Failed to create server socket");
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        log_error("Invalid host address");
        close(server_sock);
        return;
    }

    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        log_error("Connection to server failed");
        close(server_sock);
        return;
    }

    send(server_sock, "GET / HTTP/1.0\r\nHost: ", 23, 0);
    send(server_sock, host, strlen(host), 0);
    send(server_sock, "\r\nConnection: close\r\n\r\n", 24, 0);

    char response_buffer[BUFFER_SIZE];
    while (1) {
        ssize_t bytes = recv(server_sock, response_buffer, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            break;
        }
        send(client_sock, response_buffer, bytes, 0);
    }

    close(server_sock);
}

void log_error(const char *msg) {
    fprintf(stderr, "[ERROR] %s: %s\n", msg, strerror(errno));
}

void log_info(const char *msg) {
    printf("[INFO] %s\n", msg);
}