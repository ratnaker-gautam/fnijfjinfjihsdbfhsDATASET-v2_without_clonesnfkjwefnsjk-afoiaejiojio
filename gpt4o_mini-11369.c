//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_sock);
void parse_request(const char *request, char *host, char *path);
int create_server_socket(int port);
void forward_request(int server_sock, int client_sock, const char *host, const char *path);

int main() {
    int server_sock = create_server_socket(PORT);
    printf("Simple HTTP proxy server running on port %d\n", PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);

        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        handle_client(client_sock);
        close(client_sock);
    }

    close(server_sock);
    return 0;
}

int create_server_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sock);
        exit(1);
    }

    if (listen(sock, 5) < 0) {
        perror("Listen failed");
        close(sock);
        exit(1);
    }

    return sock;
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }
    buffer[bytes_read] = '\0';
    
    char host[256] = {0};
    char path[256] = {0};
    parse_request(buffer, host, path);

    if (host[0] == '\0' || path[0] == '\0') {
        fprintf(stderr, "Failed to parse request\n");
        return;
    }

    printf("Requesting: %s%s\n", host, path);
    
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(server_sock);
        return;
    }

    forward_request(server_sock, client_sock, host, path);

    close(server_sock);
}

void parse_request(const char *request, char *host, char *path) {
    char *method_line = strtok((char *)request, "\r\n");
    if (method_line) {
        sscanf(method_line, "GET %s HTTP/1.1", path);
        char *host_header = strstr(request, "Host: ");
        if (host_header) {
            sscanf(host_header, "Host: %s", host);
        }
    }
}

void forward_request(int server_sock, int client_sock, const char *host, const char *path) {
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);

    write(server_sock, request, strlen(request));
    
    char response[BUFFER_SIZE];
    int bytes_received;
    while ((bytes_received = read(server_sock, response, sizeof(response))) > 0) {
        write(client_sock, response, bytes_received);
    }
}