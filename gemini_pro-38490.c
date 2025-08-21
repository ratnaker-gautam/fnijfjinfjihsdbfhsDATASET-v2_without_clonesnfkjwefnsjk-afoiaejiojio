//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

typedef struct {
    int fd;
    char *buf;
    size_t buf_len;
} client_t;

static int handle_client(client_t *client) {
    char *req = client->buf;
    size_t req_len = client->buf_len;

    // Parse the request
    char *method = strtok(req, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
        return -1;
    }

    // Send the response
    char *body = "<h1>Hello, world!</h1>";
    size_t body_len = strlen(body);

    char *response = malloc(1024);
    snprintf(response, 1024, "HTTP/1.1 200 OK\r\nContent-Length: %ld\r\n\r\n%s", body_len, body);
    size_t response_len = strlen(response);

    write(client->fd, response, response_len);

    // Close the client connection
    close(client->fd);

    return 0;
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return -1;
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        return -1;
    }

    // Accept connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_fd = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Read the request
        char buf[1024];
        size_t buf_len = read(client_fd, buf, sizeof(buf) - 1);
        if (buf_len < 0) {
            perror("read");
            close(client_fd);
            continue;
        }
        buf[buf_len] = '\0';

        // Handle the request
        client_t client = {
            .fd = client_fd,
            .buf = buf,
            .buf_len = buf_len,
        };
        handle_client(&client);
    }

    // Close the socket
    close(sock);

    return 0;
}