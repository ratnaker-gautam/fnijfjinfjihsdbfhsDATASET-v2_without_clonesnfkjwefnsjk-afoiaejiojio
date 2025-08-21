//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct request {
    int sock;
    char *method;
    char *uri;
    char *version;
};

void handle_request(struct request *req) {
    char *message = "Hello, world!";
    char *header = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\nContent-Length: ";
    int header_len = strlen(header);
    int len = strlen(message) + header_len;

    send(req->sock, header, header_len, 0);
    send(req->sock, message, len, 0);
    close(req->sock);
}

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 3);

    while (1) {
        struct request req;
        req.sock = accept(sock, NULL, NULL);
        read(req.sock, &req.method, 5);
        read(req.sock, &req.uri, 5);
        read(req.sock, &req.version, 5);

        handle_request(&req);
    }

    close(sock);
    return 0;
}