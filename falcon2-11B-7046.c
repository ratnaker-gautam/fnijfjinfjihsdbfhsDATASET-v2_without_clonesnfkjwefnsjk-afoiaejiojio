//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 12345
#define BUF_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, client_fd, chars_read, len;
    char buffer[BUF_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        error("ERROR opening socket");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR on binding");
    }

    if (listen(server_fd, 5) < 0) {
        error("ERROR on listening");
    }

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0) {
            error("ERROR on accepting");
        }

        printf("Connected to client\n");

        while (1) {
            len = recv(client_fd, buffer, BUF_SIZE, 0);

            if (len < 0) {
                error("ERROR receiving data");
            }

            if (len == 0) {
                break;
            }

            printf("Received: %s\n", buffer);
            printf("Sending: Hello, World!\n");
            send(client_fd, "Hello, World!", strlen("Hello, World!"), 0);
        }

        printf("Disconnected from client\n");

        close(client_fd);
    }

    close(server_fd);

    return 0;
}