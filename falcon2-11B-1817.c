//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int client_fd, n;
    struct sockaddr_in client_addr;
    char buffer[1024];
    char *filename = argv[1];

    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("ERROR opening socket");

    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(SERVER_PORT);
    client_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(client_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0)
        error("ERROR on binding");

    listen(client_fd, 3);

    if ((client_fd = accept(client_fd, (struct sockaddr *)&client_addr, &n)) < 0)
        error("ERROR on accepting");

    if (read(client_fd, buffer, sizeof(buffer)) < 0)
        error("ERROR reading from socket");

    if (strcmp(buffer, "GET / HTTP/1.1\r\n\r\n") == 0) {
        FILE *fp = fopen(filename, "r");
        if (fp == NULL) {
            fprintf(stderr, "ERROR opening file %s\n", filename);
            exit(1);
        }

        n = send(client_fd, "HTTP/1.1 200 OK\r\n\r\n", 25, 0);
        if (n < 0)
            error("ERROR sending response");

        n = send(client_fd, "Hello, World!", 14, 0);
        if (n < 0)
            error("ERROR sending content");

        while (fgets(buffer, sizeof(buffer), fp))
            n = send(client_fd, buffer, strlen(buffer), 0);

        fclose(fp);
    } else {
        fprintf(stderr, "ERROR: %s\n", buffer);
    }

    close(client_fd);
    return 0;
}