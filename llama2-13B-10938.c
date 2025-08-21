//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: retro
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
    char *body;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    listen(sock, 3);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(1);
        }

        char buffer[1024];
        int len = read(client_sock, buffer, 1024);
        if (len < 0) {
            perror("read() failed");
            exit(1);
        }

        struct request *req = (struct request *)malloc(sizeof(struct request));
        req->method = buffer;
        req->uri = buffer + strlen(buffer) + 1;
        req->version = buffer + strlen(buffer) + 2;
        req->body = buffer + strlen(buffer) + 3;

        printf("Received request: method=%s, uri=%s, version=%s, body=%s\n",
               req->method, req->uri, req->version, req->body);

        free(req);

        close(client_sock);
    }

    close(sock);

    return 0;
}