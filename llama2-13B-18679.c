//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct request {
    char *method;
    char *uri;
    char *body;
    size_t len;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        struct request *req = malloc(sizeof(struct request));
        char *buf = malloc(1024);

        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Client connected...\n");

        while (1) {
            read(client_sock, buf, 1024);
            buf[1023] = '\0';
            req->method = buf;

            read(client_sock, buf, 1024);
            buf[1023] = '\0';
            req->uri = buf;

            read(client_sock, buf, 1024);
            buf[1023] = '\0';
            req->body = buf;
            req->len = strlen(req->body);

            printf("Received request: method=%s, uri=%s, body=%s\n", req->method, req->uri, req->body);

            if (strcmp(req->method, "GET") == 0) {
                printf("Serving GET request...\n");
                send_response(client_sock, 200, "OK", "Hello, world!");
            } else if (strcmp(req->method, "POST") == 0) {
                printf("Serving POST request...\n");
                send_response(client_sock, 201, "Created", "Request body received");
            } else {
                printf("Method not supported\n");
                send_response(client_sock, 405, "Method Not Supported", "Only GET and POST requests are supported");
            }
        }

        free(req);
        close(client_sock);
    }

    return 0;
}

void send_response(int sock, int status, const char *status_text, const char *body) {
    char response[1024];
    sprintf(response, "HTTP/1.1 %d %s\r\nContent-Length: %zu\r\n\r\n%s", status, status_text, strlen(body), body);
    send(sock, response, strlen(response), 0);
}