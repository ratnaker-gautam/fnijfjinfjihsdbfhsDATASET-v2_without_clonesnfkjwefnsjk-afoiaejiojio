//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct request {
    char *method;
    char *path;
    char *query;
    int len;
};

struct response {
    char *status;
    char *body;
    int len;
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Listening for incoming requests...\n");

    while (1) {
        struct request req;
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        read_request(client_sock, &req);

        // Handle request
        switch (req.method[0]) {
            case 'G': { // GET
                char *path = req.path;
                char *query = req.query;
                int len = strlen(path) + strlen(query);
                char *buf = malloc(len + 1);
                sprintf(buf, "%s%s", path, query);
                send_response(client_sock, 200, "OK", buf);
                free(buf);
                break;
            }
            case 'P': { // POST
                char *path = req.path;
                char *query = req.query;
                int len = strlen(path) + strlen(query);
                char *buf = malloc(len + 1);
                sprintf(buf, "%s%s", path, query);
                send_response(client_sock, 200, "OK", buf);
                free(buf);
                break;
            }
            default: {
                send_response(client_sock, 405, "Method Not Allowed", NULL);
                break;
            }
        }

        close(client_sock);
    }

    return 0;
}

void read_request(int sock, struct request *req) {
    char buff[1024];
    int len = recv(sock, buff, 1023, 0);
    if (len < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    req->method = buff;
    buff[len] = '\0';

    len = recv(sock, buff, 1023, 0);
    if (len < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    req->path = buff;
    buff[len] = '\0';

    len = recv(sock, buff, 1023, 0);
    if (len < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    req->query = buff;
    buff[len] = '\0';
}

void send_response(int sock, int status, char *status_text, char *body) {
    char buff[1024];
    sprintf(buff, "HTTP/1.1 %d %s\r\nContent-Length: %d\r\n\r\n", status, status_text, strlen(body));
    send(sock, buff, strlen(buff), 0);
    if (body != NULL) {
        send(sock, body, strlen(body), 0);
    }
}