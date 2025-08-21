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
    send(req->sock, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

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

    printf("Listening on port %d...\n", PORT);

    while (1) {
        struct request req;
        req.sock = accept(sock, NULL, NULL);
        if (req.sock < 0) {
            perror("accept failed");
            exit(1);
        }

        char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\n\r\n<html><body>Hello, world!</body></html>";
        send(req.sock, message, strlen(message), 0);

        handle_request(&req);

        close(req.sock);
    }

    return 0;
}