//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct request {
    char method[10];
    char uri[100];
    char version[5];
    char headers[100];
    char body[100];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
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

    struct request *req;
    req = malloc(sizeof(struct request));
    memset(req, 0, sizeof(struct request));

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(1);
        }

        // read request
        read(client_sock, req, sizeof(struct request));

        // parse request
        char *method = req->method;
        char *uri = req->uri;
        char *version = req->version;
        char *headers = req->headers;
        char *body = req->body;

        // handle request
        if (strcmp(method, "GET") == 0) {
            if (strcmp(uri, "/") == 0) {
                send_string(client_sock, "HTTP/1.1 200 OK\r\nContent-Type: text/html;charset=UTF-8\r\n\r\n<html><body>Hello, World!</body></html>");
            } else {
                send_file(client_sock, "404.html");
            }
        } else if (strcmp(method, "POST") == 0) {
            // handle POST request
            char *param = strtok(body, "&");
            int i = 0;
            while (param != NULL) {
                printf("%d: %s\n", i, param);
                i++;
                param = strtok(NULL, "&");
            }
        } else {
            send_string(client_sock, "HTTP/1.1 405 Method Not Supported\r\nContent-Type: text/html;charset=UTF-8\r\n\r\n<html><body>Method not supported</body></html>");
        }

        // send response
        send_string(client_sock, "HTTP/1.1 200 OK\r\nContent-Type: text/html;charset=UTF-8\r\n\r\n<html><body>Hello, World!</body></html>");

        close(client_sock);
    }

    return 0;
}

void send_string(int sock, char *string) {
    send(sock, string, strlen(string), 0);
}

void send_file(int sock, char *filename) {
    // not implemented
}