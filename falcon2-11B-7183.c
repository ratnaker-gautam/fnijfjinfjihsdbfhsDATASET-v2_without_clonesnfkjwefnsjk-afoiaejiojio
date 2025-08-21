//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, port;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int n;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    port = htons(server_addr.sin_port);
    printf("Waiting for connection on port %d\n", port);
    listen(server_fd, 5);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        n = read(client_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            close(client_fd);
            continue;
        }

        printf("Received: %s\n", buffer);

        n = write(client_fd, "250 OK\r\n", 8);
        if (n < 0) {
            perror("write");
            close(client_fd);
            continue;
        }

        close(client_fd);
        break;
    }

    close(server_fd);
    return 0;
}