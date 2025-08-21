//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void handle_request(int sock) {
    char buffer[1024];
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(sock, (struct sockaddr *)&client_addr, &client_len);

    printf("Connection from IP address: %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    bzero(buffer, 1024);
    read(client_fd, buffer, 1024);
    printf("Received request: %s\n", buffer);

    char *url = strtok(buffer, " ");
    if (strcmp(url, "/") == 0) {
        printf("Hello, world!");
        send(client_fd, "Hello, world!", 13, 0);
    } else {
        printf("Invalid request\n");
        close(client_fd);
    }

    close(client_fd);
}

int main() {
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

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        handle_request(client_sock);
        close(client_sock);
    }

    return 0;
}