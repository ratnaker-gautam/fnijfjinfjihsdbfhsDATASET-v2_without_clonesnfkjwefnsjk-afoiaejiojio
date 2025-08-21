//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: brave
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

int main(int argc, char *argv[]) {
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

    listen(sock, 3);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        struct request req;

        read(client_sock, &req, sizeof(req));

        printf("Received request: %s %s %s\n", req.method, req.uri, req.version);

        if (strcmp(req.method, "GET") == 0) {
            if (strcmp(req.uri, "/hello") == 0) {
                char *response = "Hello, world!";
                send(client_sock, response, strlen(response), 0);
            } else {
                char *response = "Not found";
                send(client_sock, response, strlen(response), 0);
            }
        } else if (strcmp(req.method, "POST") == 0) {
            char *body = req.body;
            char *param = strtok(body, "&");

            while (param != NULL) {
                printf("Param: %s\n", param);
                param = strtok(NULL, "&");
            }

            char *response = "Post request received";
            send(client_sock, response, strlen(response), 0);
        } else {
            char *response = "Method not supported";
            send(client_sock, response, strlen(response), 0);
        }

        close(client_sock);
    }

    return 0;
}