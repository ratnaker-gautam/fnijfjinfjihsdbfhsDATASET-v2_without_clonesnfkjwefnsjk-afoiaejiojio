//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[4096];
    int n;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Cyberpunk HTTP Proxy listening on port %d\n", PORT);

    while (1) {
        client_addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while ((n = read(client_fd, buffer, sizeof(buffer))) > 0) {
            // Parse the HTTP request
            char *method = strtok(buffer, " ");
            char *path = strtok(NULL, " ");
            char *version = strtok(NULL, "\r\n");

            printf("Request: %s %s %s\n", method, path, version);

            // Send the request to the remote server
            int remote_fd = socket(AF_INET, SOCK_STREAM, 0);
            if (remote_fd < 0) {
                perror("socket");
                exit(EXIT_FAILURE);
            }

            struct sockaddr_in remote_addr;
            remote_addr.sin_family = AF_INET;
            remote_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Replace with the actual remote server IP
            remote_addr.sin_port = htons(80);

            if (connect(remote_fd, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) < 0) {
                perror("connect");
                exit(EXIT_FAILURE);
            }

            if (write(remote_fd, buffer, n) < 0) {
                perror("write");
                exit(EXIT_FAILURE);
            }

            // Read the response from the remote server
            while ((n = read(remote_fd, buffer, sizeof(buffer))) > 0) {
                if (write(client_fd, buffer, n) < 0) {
                    perror("write");
                    exit(EXIT_FAILURE);
                }
            }

            close(remote_fd);
        }

        close(client_fd);
    }

    close(server_fd);

    return 0;
}