//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    int server_fd, new_fd, addrlen = sizeof(server_addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        fprintf(stderr, "Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Failed to bind socket\n");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        fprintf(stderr, "Failed to listen on socket\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        new_fd = accept(server_fd, (struct sockaddr *)&server_addr, &addrlen);
        if (new_fd < 0) {
            fprintf(stderr, "Failed to accept connection\n");
            exit(EXIT_FAILURE);
        }

        char buf[BUFSIZE];
        int len;

        while ((len = read(new_fd, buf, BUFSIZE)) > 0) {
            printf("%s\n", buf);
        }

        close(new_fd);
    }

    close(server_fd);
    return 0;
}