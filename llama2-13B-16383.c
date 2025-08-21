//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

struct request {
    char *method;
    char *path;
    char *query;
};

struct response {
    char *status;
    char *body;
};

void handle_request(int sock, struct request *req) {
    char *method = req->method;
    char *path = req->path;
    char *query = req->query;

    if (strcmp(method, "GET") == 0) {
        if (strcmp(path, "/") == 0) {
            send_response(sock, "HTTP/1.1 200 OK", "Content-Type: text/html\r\n\r\n<html><body>Hello, world!</body></html>");
        } else if (strcmp(path, "/favicon.ico") == 0) {
            send_response(sock, "HTTP/1.1 200 OK", "Content-Type: image/x-icon\r\n\r\n");
        } else {
            send_response(sock, "HTTP/1.1 404 NOT FOUND", "Content-Type: text/html\r\n\r\n<html><body>Page not found</body></html>");
        }
    } else if (strcmp(method, "POST") == 0) {
        if (strcmp(path, "/echo") == 0) {
            char buffer[BUFFER_SIZE];
            read_request(sock, buffer, BUFFER_SIZE);
            send_response(sock, "HTTP/1.1 200 OK", "Content-Type: text/html\r\n\r\n<html><body>You said: %s</body></html>", buffer);
        } else {
            send_response(sock, "HTTP/1.1 405 Method Not Allowed", "Content-Type: text/html\r\n\r\n<html><body>Method not allowed</body></html>");
        }
    } else {
        send_response(sock, "HTTP/1.1 400 Bad Request", "Content-Type: text/html\r\n\r\n<html><body>Bad request</body></html>");
    }
}

void send_response(int sock, char *status, char *body) {
    char *message = malloc(strlen(status) + strlen(body) + 1);
    sprintf(message, "%s %s\r\nContent-Type: text/html\r\n\r\n%s", status, body, body);
    send(sock, message, strlen(message), 0);
    free(message);
}

void read_request(int sock, char *buffer, size_t size) {
    ssize_t bytes_read = read(sock, buffer, size);
    if (bytes_read < 0) {
        perror("read");
        exit(1);
    }
    buffer[bytes_read] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    int port = atoi(argv[1]);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = INADDR_ANY
    };

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(sock, 3);

    struct request req;
    char *method;
    char *path;
    char *query;

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        read_request(client_sock, req.method, BUFFER_SIZE);
        read_request(client_sock, req.path, BUFFER_SIZE);
        read_request(client_sock, req.query, BUFFER_SIZE);

        handle_request(client_sock, &req);

        close(client_sock);
    }

    return 0;
}