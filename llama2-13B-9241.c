//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: active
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
    char *version;
    char *headers[10];
    char *body;
};

void handle_request(int sock, struct request *req) {
    char *method = req->method;
    char *uri = req->uri;
    char *version = req->version;
    char *headers[10];
    char *body;

    if (strcmp(method, "GET") == 0) {
        if (strcmp(uri, "/") == 0) {
            body = "Hello, World!\n";
        } else {
            body = "Not found";
        }
    } else if (strcmp(method, "POST") == 0) {
        body = req->body;
    } else {
        body = "Method not supported";
    }

    printf("Method: %s\n", method);
    printf("URI: %s\n", uri);
    printf("Version: %s\n", version);
    printf("Headers:\n");
    for (int i = 0; i < 10; i++) {
        printf("  %s: %s\n", headers[i], req->headers[i]);
    }
    printf("Body: %s\n", body);

    send(sock, body, strlen(body), 0);
    close(sock);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 3);

    struct request req;
    char buffer[1024];

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        read(client_sock, buffer, 1024);
        req.method = buffer;
        req.uri = buffer + strlen(req.method) + 1;
        req.version = buffer + strlen(req.method) + strlen(req.uri) + 1;
        req.headers[0] = buffer + strlen(req.method) + strlen(req.uri) + 2;
        req.body = buffer + strlen(req.method) + strlen(req.uri) + 3;

        handle_request(client_sock, &req);
    }

    close(sock);
    return 0;
}