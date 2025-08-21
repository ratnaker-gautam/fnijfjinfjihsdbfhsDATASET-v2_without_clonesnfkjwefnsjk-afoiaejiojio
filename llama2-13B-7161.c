//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct request {
    char *method;
    char *uri;
    char *version;
    char *headers[5];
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

    struct request *req;
    while ((req = (struct request *) malloc(sizeof(struct request))) != NULL) {
        int client_sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            free(req);
            continue;
        }

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            close(client_sock);
            free(req);
            continue;
        }

        char *method = buffer;
        char *uri = strtok(buffer, " ");
        char *version = strtok(NULL, " ");
        char *headers = strtok(NULL, "\n");
        char *body = strtok(NULL, "\n");

        printf("Method: %s\n", method);
        printf("URI: %s\n", uri);
        printf("Version: %s\n", version);
        printf("Headers: %s\n", headers);
        printf("Body: %s\n", body);

        free(req);
    }

    close(sock);
    return 0;
}