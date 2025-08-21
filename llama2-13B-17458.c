//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1024

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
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

    printf("Listening on port 1234...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[256];
        int bytes_read = recv(client_sock, buffer, 256, 0);
        if (bytes_read < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received packet: %s\n", buffer);

        // Perform port scanning here
        if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
            char *host = strtok(buffer, " ");
            char *port = strtok(NULL, " ");
            if (host && port) {
                printf("Host: %s, Port: %s\n", host, port);
            }
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}