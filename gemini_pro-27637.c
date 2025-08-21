//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFSIZE 1024

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket creation failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        return EXIT_FAILURE;
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen failed");
        return EXIT_FAILURE;
    }

    for (;;) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept failed");
            continue;
        }

        char buffer[BUFFSIZE];
        int n = read(client_fd, buffer, BUFFSIZE);
        if (n == -1) {
            perror("read failed");
            close(client_fd);
            continue;
        }

        char *response = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: text/html\r\n"
                         "\r\n"
                         "<html><body><h1>Hello, world!</h1></body></html>";

        if (write(client_fd, response, strlen(response)) == -1) {
            perror("write failed");
            close(client_fd);
            continue;
        }

        close(client_fd);
    }

    close(server_fd);
    return EXIT_SUCCESS;
}