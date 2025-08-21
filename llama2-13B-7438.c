//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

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
            struct response res;
            res.status = "200 OK";
            res.body = "Hello, world!";
            send_response(sock, res);
        } else if (strcmp(path, "/random") == 0) {
            int num = rand() % 100;
            char buf[10];
            sprintf(buf, "%d", num);
            struct response res;
            res.status = "200 OK";
            res.body = buf;
            send_response(sock, res);
        } else {
            struct response res;
            res.status = "404 Not Found";
            res.body = "Invalid request";
            send_response(sock, res);
        }
    } else if (strcmp(method, "POST") == 0) {
        struct request *req_parsed;
        char *data;
        int len;

        // Parse request body
        recv_response(sock, &req_parsed, &data, &len);

        if (strcmp(req_parsed->path, "/random") == 0) {
            int num = rand() % 100;
            char buf[10];
            sprintf(buf, "%d", num);
            free_request(req_parsed);
            struct response res;
            res.status = "200 OK";
            res.body = buf;
            send_response(sock, res);
        } else {
            free_request(req_parsed);
            struct response res;
            res.status = "404 Not Found";
            res.body = "Invalid request";
            send_response(sock, res);
        }
    } else {
        struct response res;
        res.status = "405 Method Not Supported";
        res.body = "Method not supported";
        send_response(sock, res);
    }
}

void send_response(int sock, struct response res) {
    char *status = res.status;
    char *body = res.body;
    send(sock, status, strlen(status), 0);
    send(sock, body, strlen(body), 0);
}

void recv_response(int sock, struct request **req, char **data, int *len) {
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    *data = buffer;
    *len = strlen(buffer);
    struct request *new_req = malloc(sizeof(struct request));
    new_req->method = strtok(buffer, " ");
    new_req->path = strtok(NULL, " ");
    new_req->query = strtok(NULL, "?");
    *req = new_req;
}

void free_request(struct request *req) {
    free(req->method);
    free(req->path);
    free(req->query);
    free(req);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 3);

    while (1) {
        struct request *req;
        char *data;
        int len;

        recv_response(sock, &req, &data, &len);
        handle_request(sock, req);
        free_request(req);
    }

    close(sock);
    return 0;
}