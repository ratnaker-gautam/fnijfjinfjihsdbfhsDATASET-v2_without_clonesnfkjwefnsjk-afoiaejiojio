//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: accurate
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
    char *body;
};

struct response {
    char *status;
    char *body;
};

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

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        char *request = buffer;
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *body = strtok(NULL, "\r\n");

        struct response response;
        response.status = "200 OK";
        response.body = "Hello, world!";

        char *response_buffer = malloc(1024);
        sprintf(response_buffer, "%s\r\n%s", response.status, response.body);

        send(client_sock, response_buffer, strlen(response_buffer), 0);

        free(response_buffer);

        close(client_sock);
    }

    return 0;
}