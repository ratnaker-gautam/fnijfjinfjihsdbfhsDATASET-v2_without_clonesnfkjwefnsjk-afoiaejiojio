//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_BUFFER 4096

void handle_client(int client_socket);
void parse_request(char *request, char *host, char *path);
int create_connection(const char *host, int port);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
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

    printf("Listening on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accepting client failed");
            continue;
        }

        printf("Client connected.\n");
        handle_client(client_socket);
        close(client_socket);
        printf("Client disconnected.\n");
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[MAX_BUFFER];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Reading from client failed");
        return;
    }
    
    buffer[bytes_read] = '\0';
    printf("Request:\n%s\n", buffer);

    char host[256], path[256];
    parse_request(buffer, host, path);

    int remote_socket = create_connection(host, 80);
    if (remote_socket < 0) {
        write(client_socket, "HTTP/1.1 502 Bad Gateway\r\n\r\n", 30);
        return;
    }

    write(remote_socket, buffer, bytes_read);
    while ((bytes_read = read(remote_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_read);
    }

    close(remote_socket);
}

void parse_request(char *request, char *host, char *path) {
    char *method = strtok(request, " ");
    char *url = strtok(NULL, " ");
    
    // Extracting the host and path
    strcpy(path, url);
    char *protocol = strstr(url, "://");
    if (protocol) {
        url = protocol + 3; // Move past "://"
    }

    char *port_pos = strchr(url, ':');
    char *path_pos = strchr(url, '/');

    if (port_pos && (!path_pos || port_pos < path_pos)) {
        strncpy(host, url, port_pos - url);
        host[port_pos - url] = '\0';
        strcpy(path, path_pos);
    } else {
        if (path_pos) {
            strncpy(host, url, path_pos - url);
            host[path_pos - url] = '\0';
            strcpy(path, path_pos);
        } else {
            strcpy(host, url);
            path[0] = '\0';
        }
    }
}

int create_connection(const char *host, int port) {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;

    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sock);
        return -1;
    }

    server_addr.sin_port = htons(port);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sock);
        return -1;
    }

    return sock;
}