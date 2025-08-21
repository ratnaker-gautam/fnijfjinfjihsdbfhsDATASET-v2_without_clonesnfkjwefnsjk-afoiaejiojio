//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct request {
    int sock;
    char method[10];
    char url[100];
    char *message;
};

void handle_request(struct request *req) {
    char *message = "Hello, world!";
    char *url = req->url;
    if (strcmp(req->method, "GET") == 0) {
        printf("GET request for %s\n", url);
    } else if (strcmp(req->method, "POST") == 0) {
        printf("POST request for %s with message: %s\n", url, req->message);
    } else {
        printf("Unsupported method %s\n", req->method);
    }
    send(req->sock, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    listen(sock, 3);
    printf("Server listening on port %d...\n", PORT);
    while (1) {
        struct request req;
        req.sock = accept(sock, NULL, NULL);
        read(req.sock, &req.method, 10);
        read(req.sock, &req.url, 100);
        read(req.sock, &req.message, strlen(req.message));
        handle_request(&req);
        close(req.sock);
    }
    return 0;
}